#pragma once
#include "arm.h"
#include "function.h"

CArm::CArm(Point p,bool _LR_check)
{
	LR_check = _LR_check;
	if (LR_check) {
		img = LoadGraph("image\\rightarm.png");
	}
	else {
		img = LoadGraph("image\\leftarm.png");
	}

	pos = p;
	ImgWidth = 16;
	ImgHeight = 32;

	vec.y = ImgHeight;

	ID = (int)ObjID::ARM;
}

int CArm::Action(const ObjList& base, ObjList& add_list)
{
	return 0;
}

void CArm::Draw()
{
	DrawGraph(pos.x, pos.y, img, true);
}