#pragma once
#include "hitobj.h"
#include "2D_function.h"

CHitobj::CHitobj(Point p, Vector v, int w, int h, int atime, int _ID)
{
	pos = p;
	vec = v;

	ImgWidth = w;
	ImgHeight = h;
	is_hit = false;
	alive_time = atime;

	ID = _ID;
}

int CHitobj::Action(const ObjList& base,ObjList& add_base)
{
	//アームの当たり判定
	if (ID == (int)ObjID::ARM)
	{
		for (auto i = base.begin(); i != base.end(); i++)
		{
			//燃えるゴミ
			if ((*i)->ID == (int)ObjID::BURNABLE)
			{
				if (HitCheck_Box(this, (*i).get()))
				{
					(*i)->vec = vec;
					(*i)->isHit = true;
					(*i)->vec.y -= g;
				}
				else
				{
					(*i)->isHit = false;
				}
			}
			//鉄くず
			if ((*i)->ID == (int)ObjID::CRUMB)
			{
				if (HitCheck_Box(this, (*i).get()))
				{
					(*i)->vec = vec;
					(*i)->isHit = true;
					(*i)->vec.y -= g;
				}
				else
				{
					(*i)->isHit = false;
				}
			}
			//プラスティック
			if ((*i)->ID == (int)ObjID::PLASTIC)
			{
				if (HitCheck_Box(this, (*i).get()))
				{
					(*i)->vec = vec;
					(*i)->isHit = true;
					(*i)->vec.y -= g;
				}
				else
				{
					(*i)->isHit = false;
				}

				//if ((*i)->radius == -1)
				//{

				//}
				//else if ((*i)->radius > 0)
				//{
				//	if (HitCheck_Box_Circle((*i).get(), this, (*i)->radius))
				//	{
				//		(*i)->vec = vec;
				//		(*i)->vec.y -= g;
				//	}
				//}
			}
		}
	}

	if (ID == (int)ObjID::GDELETE)
	{
		for (auto i = base.begin(); i != base.end(); i++)
		{
			if (HitCheck_Box(this, (*i).get()))
			{
				if ((*i)->ID == (int)ObjID::BURNABLE || (*i)->ID == (int)ObjID::CRUMB || (*i)->ID == (int)ObjID::PLASTIC)
				{
					//ゴミの消去
					//(*i)->FLAG = false;
				}
			}
		}
	}

	if (alive_time == 0)
		FLAG = false;
	if (alive_time > 0)
		alive_time--;

	return 0;
}

void CHitobj::Draw()
{
	//DrawBox(pos.x, pos.y, pos.x + ImgWidth, pos.y + ImgHeight, GetColor(255, 255, 0), true);
}