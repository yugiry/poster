#pragma once
#include "objBase.h"

class CHitobj :public BaseVector
{
public:
	//座標、移動力、横幅、縦幅、生存時間、ＩＤ
	CHitobj(Point, Vector, int, int, int, int);

	int Action(const ObjList&, ObjList&);
	void Draw();


	int alive_time{ -1 };
	float g{ 0.5f };
	int metal_count{ 0 };
	int paper_count{0};

	int down{ 0 };
	bool is_hit{false};//当たったかどうか
};