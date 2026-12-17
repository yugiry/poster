#pragma once
#include "pressmachine.h"
#include "function.h"
#include "hitobj.h"
#include "scrap.h"
#include "wall.h"

CPressmachine::CPressmachine(CWall& _wall)
{
	img = LoadGraph("image\\Pressmacine.png");
	pos.x = 0;
	pos.y = 100;
	//wall_obj& _wall;
	ImgWidth = 250;
	ImgHeight = 20;

	Top.x = Bottom.x = 0;
	Top.y = 400; Bottom.y = WINDOW_HEIGHT-ImgHeight;

	Thit_Size.x = 250; Thit_Size.y = 20;
	Bhit_Size.x = 250; Bhit_Size.y = 20;
	is_create = true;//最初は生成済みのため、true
}

int CPressmachine::Action(const ObjList& base,ObjList& add_base)
{
	//プレス機を下げる
	if (CheckHitKey(KEY_INPUT_I) && !press_start && can_press)
	{
		press_start = true;
	}

	//当たり判定
	{
		for (auto i = base.begin(); i != base.end(); i++)
		{
			if ((*i)->ID == (int)ObjID::BURNABLE || (*i)->ID == (int)ObjID::CRUMB || (*i)->ID == (int)ObjID::PLASTIC)
			{
				if (HitCheck_Box(Bottom.x, Bottom.y, (*i)->pos.x, (*i)->pos.y, Bhit_Size.x, Bhit_Size.y, (*i)->ImgWidth, (*i)->ImgHeight))
				{
					bottom_hit = true;
				}
			}

			if ((*i)->ID == (int)ObjID::WALL)
			{
				if (HitCheck_Box(pos.x, pos.y, (*i)->pos.x, (*i)->pos.y, ImgWidth, ImgHeight, (*i)->ImgWidth, (*i)->ImgHeight))
				{
					reverse = true;
					more_press = false;
					vec.y = 0;
					wall_obj = dynamic_cast<CWall*>((*i).get());
				}
			}
		}
		for (auto i = base.begin(); i != base.end(); i++)
		{
			if ((*i)->ID == (int)ObjID::BURNABLE || (*i)->ID == (int)ObjID::CRUMB || (*i)->ID == (int)ObjID::PLASTIC)
			{
				if (HitCheck_Box(Top.x, Top.y, (*i)->pos.x, (*i)->pos.y, Thit_Size.x, Thit_Size.y, (*i)->ImgWidth, (*i)->ImgHeight) && bottom_hit)
				{
					can_press = true;
				}
			}
		}
	}

	if (press_start)
	{
		if (HitCheck_Box(pos.x, pos.y, Top.x, Top.y, ImgWidth, ImgHeight, Thit_Size.x, Thit_Size.y) && !more_press && !reverse)
		{
			more_press = true;
			Point p{ pos.x + 5,pos.y + ImgHeight + 10 };
			Vector v{ 0,0 };
			//スクラップの生成
			add_base.push_back(make_unique<CScrap>(p));
			//当たり判定のオブジェクトを作成
			add_base.push_back(make_unique<CHitobj>(Top, v, Thit_Size.x, Top.y + Bottom.y + Bhit_Size.y, 100, (int)ObjID::GDELETE));
		}
		if (!reverse)vec.y = speed;
		else vec.y = -speed;

		if (more_press)
		{
			vec.y = speed / 2;
		}
	}

	if (reverse && pos.y <= 100)
	{
		can_press = false;
		reverse = false;
		bottom_hit = false;
		press_start = false;
		pos.y = 100;
	}

	if (reverse && pos.y < 300 && pos.y > WINDOW_WIDTH - 100)
	{
		floor_delete = true;
	}

	pos.y += vec.y;

	if (!bottom_hit)can_press = false;
	bottom_hit = false;

	if (floor_delete)
	{
		delete_timer++;//削除タイマーを起動

		if (delete_timer > delete_timer_max)
		{
			delete_timer = 0;
			floor_delete = false;
		}
		//床を削除
		if (wall_obj)
		{
			wall_obj->FLAG = false;
			wall_obj = nullptr;
			is_create = false;
		}
	}
	else
	{
		if (!is_create)
		{
			//新しい床を生成
			Point p;int w;int h;
			p.x = 0; p.y = WINDOW_HEIGHT - 10; w = 250; h = 10;
			add_base.push_back(make_unique<CWall>(p,w,h));
			is_create = true;
		}
	}

	return 0;
}

void CPressmachine::Draw()
{
	//天井
	//DrawGraph(Top.x, Top.y, img, true);
	//床
	//DrawGraph(Bottom.x, Bottom.y, img, true);

	if (press_start)
		DrawGraph(pos.x, pos.y, img, true);
}