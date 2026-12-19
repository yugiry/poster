#pragma once
#include "objBase.h"

class CScrap :public BaseVector
{
public:
	CScrap(Point);//位置、金属ゴミの数、紙の数

	int Action(const ObjList& ,ObjList&);
	void Draw();

	float g{ 0.98f };
	int metal_count{0};//金属が何個含まれているのか
	int paper_count{ 0 };//紙が何個含まれているのか
};