//ゲームシーン
#include "DxLib.h"
#include "Scene_Manager.h"
#include "game.h"
#include "function.h"
#include "result.h"

//コンストラクタ
CGame::CGame(CManager* p) :CScene(p){
	Point pos; int w, h;
	//壁生成
	{

	}

}
CGame::CGame(CManager* p,ObjList carry) :CScene(p) {
}

//更新処理
int CGame::UpDate(){
	//更新処理
	ObjList add_list;//追加処理用オブジェクトリスト
	for (auto& obj : base)
		switch (obj->Action(base, add_list))
		{
		case 1://正しい
			G_SCORE++;
			break;
		case 2://間違い
			G_SCORE--;
			break;
		}

	//オブジェクト追加処理
	for (auto& obj : add_list)
		base.push_back(move(obj));

	//削除処理
	erase_if(base, [](const auto& obj) {return !obj->FLAG; });

	//オブジェクトのソート処理(クイックソート)指定したインデックス間
	ObjSort_Quick(base, 0, base.size() - 1);

	if (CheckHitKey(KEY_INPUT_Y)) {
		manager->Scene_Change(make_unique<CResult>(manager));
		return 0;
	}

	return 0;
}

//描画処理
void CGame::Draw()
{
	//オブジェクト個数
	DrawFormatString(0, 0, GetColor(255, 255, 255), "Object_Count = %d", base.size());
	
	for (auto& obj : base) obj->Draw();
}

CGame::~CGame()
{

}
