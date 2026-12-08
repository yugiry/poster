#pragma once
#include "objBase.h"

class CScrap :public BaseVector
{
public:
	CScrap(Point);

	int Action(const ObjList& ,ObjList&);
	void Draw();

	float g{ 0.5f };
};