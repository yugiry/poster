#pragma once
#include "objBase.h"

class CCan :public BaseVector
{
public:
	CCan(Point);

	int Action(const ObjList&, ObjList&);
	void Draw();

	Point dpos{ 0,0 };
	float g{ 0.5f };
};