//ゲームシーンヘッダ
#pragma once
#include "Scene_Manager.h"
#include "objBase.h"
#include "CCamera.h"
#include "hitchecker.h"



//ゴミの最大個数
const int TRASH_MAX_COUNT{20};

class CGame :public CScene
{
private:
	int trash_count{-1};//ゴミの個数
	int trash_max_pop{ 5 };//一度に出せるゴミの数
	float trash_pop_timer{0.0f};//ゴミが出現するまでの時間
	Point trash_pop_point{ WINDOW_WIDTH / 2 - 200 , 200};//ゴミの出現ポイント
	float trash_pop_max_timer{ 600.0f};//ゴミを出すまでの最大時間//初期時間10秒

public:
	//オブジェクト
	ObjList base;

	//コンストラクタ
	CGame(CManager*);
	CGame(CManager*, ObjList);

	//デストラクタ
	~CGame();

	int UpDate();//更新処理
	void Draw();//描画処理

	//指定したオブジェクトを数える
	int CountObj(int _id) {
		int count = 0;
		for (auto& obj : base) {
			if (obj->ID == _id && obj->FLAG) count++;
		}
		return count;
	}
	//オブジェクトを引き継ぐ
	void ReceiveObj(ObjList obj) {
		for (auto& x : obj)
			base.push_back(move(x));
	}

	HitChecker* hitchecker = new HitChecker();//当たり判定
	//CCamera* camera;//カメラオブジェクト
};