#pragma once
#include "objBase.h"

class CIncinerator :public BaseVector
{
public:
	CIncinerator();

	int Action(const ObjList& ,ObjList&);
	void Draw();

private:
	int image{ -1 };
};