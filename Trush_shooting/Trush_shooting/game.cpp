//ゲームシーン
#include "DxLib.h"
#include "Scene_Manager.h"
#include "game.h"
#include "function.h"
#include "result.h"
#include "object.h"

#include "wall.h"
#include "crane.h"

//ゴミ
#include "can.h"
#include "paper.h"

//仕分け機械
#include "incinerator.h"
#include "pressmachine.h"

//UI
#include "score_bar.h"

//コンストラクタ
CGame::CGame(CManager* p) :CScene(p){

	//アーム生成
	base.push_back(make_unique<CCrane>());

	//仕分け機械生成
	base.push_back(make_unique<CIncinerator>());
	base.push_back(make_unique<CPressmachine>());

	Point pos; int w, h;
	//壁生成
	{
		pos.x = 250; pos.y = 200; w = 20; h = WINDOW_HEIGHT - pos.y;
		base.push_back(make_unique<CWall>(pos,w,h));
		pos.x = 580; pos.y = 200; w = 20; h = WINDOW_HEIGHT - pos.y;
		base.push_back(make_unique<CWall>(pos, w, h));
		pos.x = 850; pos.y = 0; w = 20; h = WINDOW_HEIGHT - pos.y;
		base.push_back(make_unique<CWall>(pos, w, h));
		pos.x = 0; pos.y = WINDOW_HEIGHT - 10; w = 250; h = 10;
		base.push_back(make_unique<CWall>(pos, w, h));
		pos.x = 260; pos.y = WINDOW_HEIGHT - 10; w = 580 - pos.x; h = 10;
		base.push_back(make_unique<CWall>(pos, w, h));
		pos.x = 590; pos.y = WINDOW_HEIGHT - 10; w = 850 - pos.x; h = 10;
		base.push_back(make_unique<CWall>(pos, w, h));
	}

	//オブジェクト生成
	pos.x = WINDOW_WIDTH / 2 - 200;
	pos.y = WINDOW_HEIGHT - 100;

	//for (int j = 0; j < 10; j++)
	//{
	//	for (int i = 0; i < 4; i++)
	//	{
	//		if(j < 0)
	//		base.push_back(make_unique<CCan>(pos));
	//		else
	//		base.push_back(make_unique<CPaper>(pos));

	//		pos.x += 32;
	//	}
	//	pos.y -= 32;
	//	pos.x -= 32 * 4;
	//}



	//UI生成
	pos = {1000,250};
	base.push_back(make_unique<CScore_Bar>(pos));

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
			G_SCORE += 10;
			break;
		case 2://間違い
			G_SCORE -= 5;
			break;
		}

	//オブジェクト追加処理
	for (auto& obj : add_list)
		base.push_back(move(obj));


	//当たり判定関数
	hitchecker->CheckerUpdate(base);

	//削除処理
	erase_if(base, [](const auto& obj) {return !obj->FLAG; });

	//オブジェクトのソート処理(クイックソート)指定したインデックス間
	ObjSort_Quick(base, 0, base.size() - 1);

	if (CheckHitKey(KEY_INPUT_Y)) {
		manager->Scene_Change(make_unique<CResult>(manager,false));
		return 0;
	}
	if (CheckHitKey(KEY_INPUT_T)) {
		manager->Scene_Change(make_unique<CResult>(manager, true));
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
