#pragma once
#include "objBase.h"

class CWall :public BaseVector
{
public:
	CWall(Point, int, int);

	int Action(const ObjList&, ObjList&);
	void Draw();
};