#pragma once
#include "objBase.h"
#include "wall.h"
class CPressmachine :public BaseVector
{
public:
	CPressmachine(CWall*);

	int Action(const ObjList&,ObjList&);
	void Draw();

	bool press_start{ false };
	bool bottom_hit{ false };
	bool can_press{ false };
	bool reverse{ false };
	bool more_press{ false };
	bool floor_delete{false};//床削除用フラグ
	bool is_create{ false };//生成フラグ

	float delete_timer{0.0f};//床消去タイマー
	float delete_timer_max{40.0f};//床を消去する最大時間
	float speed{ 3.0f };

	Point Bottom{ 0,0 };
	Vector Bhit_Size{ 0,0 };
	Point Top{ 0,0 };
	Vector Thit_Size{ 0,0 };

	CWall* wall_obj;//削除したい床オブジェクトのポインター
	int image{-1};
};