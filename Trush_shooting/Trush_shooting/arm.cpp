#pragma once
#include "arm.h"
#include "function.h"

CArm::CArm(Point p)
{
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
	FreeDrawBox(pos, vec, ImgWidth, ImgHeight);
}