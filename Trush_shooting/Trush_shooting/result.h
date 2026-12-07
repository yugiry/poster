#pragma once
#include "main.h"
#include "Scene_Manager.h"
#include "objBase.h"
#include "CCamera.h"

class CResult :public CScene
{
public:
	//コンストラクタ
	CResult(CManager*,bool);

	//デストラクタ
	~CResult() {};

	int UpDate();//更新処理
	void Draw();//描画処理

private:
	int n_game_clear_image{ -1 };
	int n_game_over_image{ -1 };

	bool n_is_clear{ false };
};
