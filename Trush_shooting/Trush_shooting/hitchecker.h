#pragma once
#include "objBase.h"

class HitChecker
{
public:
	HitChecker();

#pragma region 関数

	int CheckerUpdate(const ObjList&);
	void HitCheck_PW_Axis(BaseVector*, BaseVector*);
	void HitCheck_CW(BaseVector*, BaseVector*);
	void HitCheck_PP_Axis(BaseVector*, BaseVector*);
	void HitCheck_CC(BaseVector*, BaseVector*);
	void HitCheck_PC(BaseVector*, BaseVector*);
	bool CheckInPolygon(vector<Point>, Point);

	void Draw();
#pragma endregion

#pragma region 定数
	const float ANGLE_MAX_TIMER = 30.0f;
	const float CHAIN_HIT_MIN_TIMER = 17.0f;//連続接触時の許容最低タイマー
	const float CHAIN_HIT_MAX_TIMER = 50.0f;//連続接触時の許容最高タイマー

#pragma endregion

#pragma region 変数

	//vector<Vector> shortrang_vec;//
	bool object_hit{ false };
	float angle_power{ 0.0f };//角速度に加算する値
	float angle_set_timer = ANGLE_MAX_TIMER;
	float chain_hit_timer{0.0f};//次の接触までのタイマー

	Point contact{ 0,0 };//回転用の接触点
	Vector normal{ 0,0 };//カベから物体への法線ベクトル

#pragma endregion
};