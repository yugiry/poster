#pragma once
#include "wall.h"
#include "function.h"

CWall::CWall(Point p, int w, int h)
{
	pos = p;

	ImgWidth = w;
	ImgHeight = h;

	ID = (int)ObjID::WALL;
}

int CWall::Action(const ObjList& base,ObjList& add_base)
{
	return 0;
}

void CWall::Draw()
{
	DrawBox(pos.x, pos.y, pos.x + ImgWidth, pos.y + ImgHeight, GetColor(100, 100, 100), true);
}