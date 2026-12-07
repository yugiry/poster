#pragma once
#include "objBase.h"

class CArm :public BaseVector
{
public:
	CArm(Point);

	int Action(const ObjList&, ObjList&);
	void Draw();
};