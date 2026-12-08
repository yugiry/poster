#pragma once
#include "incinerator.h"
#include "function.h"


CIncinerator::CIncinerator()
{
	pos.x = 640;
	pos.y = 550;
	image = LoadGraph("image\\Fire.png");
	ImgWidth = 260;
	ImgHeight = 260;
	pri = 5;
	ID = (int)ObjID::INCINERATOR;
}

int CIncinerator::Action(const ObjList& base ,ObjList& add_base)
{
	//当たり判定
	for (auto i = base.begin(); i != base.end(); i++)
	{
		//燃えるゴミ
		{
			if ((*i)->ID == (int)ObjID::BURNABLE)
			{
				if (HitCheck_Box(this, (*i).get()))
				{
					(*i)->FLAG = false;
					return 1;
				}
			}
		}
		//鉄ごみ
		{
			if ((*i)->ID == (int)ObjID::CRUMB)
			{
				if (HitCheck_Box(this, (*i).get()))
				{
					(*i)->FLAG = false;
					return 2;
				}

			}
		}
		//プラスティック
		{
			if ((*i)->ID == (int)ObjID::PLASTIC)
			{
				if (HitCheck_Box(this, (*i).get()))
				{
					(*i)->FLAG = false;
					return 2;
				}

			}
		}
	}

	return 0;
}

void CIncinerator::Draw()
{
	//DrawBox(pos.x, pos.y, pos.x + ImgWidth, pos.y + ImgHeight, GetColor(255, 0, 0), false);
	DrawExtendGraph(pos.x, pos.y, pos.x + ImgWidth, pos.y + ImgHeight, image, true);
}