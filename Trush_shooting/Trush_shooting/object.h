#pragma once
#include "objBase.h"


class CObject :public BaseVector
{
public:
	CObject(int);

	int Action(const ObjList&, ObjList&);
	void Draw();

	bool can{ false };
private:
	float angle_base{ 0 };//-90‚©‚ç90‚Ì”ÍˆÍ‚ğæ“¾‚·‚é•Ï”
};