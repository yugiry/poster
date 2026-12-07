#pragma once
#include "can.h"
#include "function.h"

CCan::CCan(Point p)
{
	dpos = p;

	img = LoadGraph("image\\Trash.png");

	ImgWidth = 32;
	ImgHeight = 32;

	CutX = 0;
	CutY = 0;

	pos.x = dpos.x + ImgWidth / 2;
	pos.y = dpos.y + ImgHeight / 2;
	

	angle = 0;
	rc = 0.5f;
	mass = 1.0f;
	vertex_num = 4;

	//í∏ì_ÇÃèâä˙âª
	Vector v = { -ImgWidth / HALF, -ImgHeight / HALF };
	vertexs_vec.push_back(v);
	v = { ImgWidth / HALF, -ImgHeight / HALF };
	vertexs_vec.push_back(v);
	v = { ImgWidth / HALF,ImgHeight / HALF };
	vertexs_vec.push_back(v);
	v = { -ImgWidth / HALF,ImgHeight / HALF };
	vertexs_vec.push_back(v);

	for (int i = 0; i < vertex_num; i++)
	{
		int j = i + 1;
		if (j == vertex_num)j = 0;

		Poly poly;

		Point p = { pos.x,pos.y };
		float a = 0;
		poly.vertex.push_back(p);
		poly.angle.push_back(a);
		p = { pos.x + vertexs_vec[i].x,pos.y + vertexs_vec[i].y };
		a = GetAngle(vertexs_vec[i]);
		poly.vertex.push_back(p);
		poly.angle.push_back(a);
		p = { pos.x + vertexs_vec[j].x,pos.y + vertexs_vec[j].y };
		a = GetAngle(vertexs_vec[j]);
		poly.vertex.push_back(p);
		poly.angle.push_back(a);

		tri.push_back(poly);
	}

	pri = 2;
	ID = (int)ObjID::CRUMB;
	PhysID = (int)ObjID::POLYGON;
}

int CCan::Action(const ObjList& base, ObjList& add_base)
{
	//èdóÕÅ~éøó 
	if(!isHit)
	vec.x = 0;
	vec.y += g * mass;
	UpDateVertexPosition_Screen(this);
	isHit = false;
	return 0;
}

void CCan::Draw()
{
	DrawRectRotaGraph(pos.x, pos.y, CutX, CutY, ImgWidth, ImgHeight, 1, RADIAN(angle), img, true);
	//	DrawCircle(pos.x, pos.y, 4, 0xff0000, true);

	//for (int i = 0; i < tri.size(); i++)
	//{
	//	//int i = 0;
	//	DrawLine(tri[i].vertex[0].x, tri[i].vertex[0].y, tri[i].vertex[1].x, tri[i].vertex[1].y, 0xffffff, true);
	//	DrawLine(tri[i].vertex[1].x, tri[i].vertex[1].y, tri[i].vertex[2].x, tri[i].vertex[2].y, 0xffffff, true);
	//	DrawLine(tri[i].vertex[2].x, tri[i].vertex[2].y, tri[i].vertex[0].x, tri[i].vertex[0].y, 0xffffff, true);
	//}

}