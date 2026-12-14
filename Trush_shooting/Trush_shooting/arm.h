#pragma once
#include "objBase.h"

class CArm :public BaseVector
{
public:
	CArm(Point, bool);

	int Action(const ObjList&, ObjList&);
	void Draw();

	bool LR_check{ false };
};