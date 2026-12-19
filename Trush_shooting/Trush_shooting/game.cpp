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

bool IsMove = false;

//コンストラクタ
CGame::CGame(CManager* p) :CScene(p){
	G_SCORE = 0;//初期化
	//アーム生成
	base.push_back(make_unique<CCrane>());


	Point pos{ 0,0 }; int w{ 0 }, h{0};
	//壁生成
	CWall* press_wall{ nullptr };
	{
		pos.x = 250; pos.y = 200; w = 20; h = WINDOW_HEIGHT - pos.y;
		base.push_back(make_unique<CWall>(pos,w,h));
		pos.x = 580; pos.y = 200; w = 20; h = WINDOW_HEIGHT - pos.y;
		base.push_back(make_unique<CWall>(pos, w, h));
		pos.x = 850; pos.y = 0; w = 20; h = WINDOW_HEIGHT - pos.y;
		base.push_back(make_unique<CWall>(pos, w, h));

		//プレス機用壁
		pos.x = 0; pos.y = WINDOW_HEIGHT - 10; w = 250; h = 10;
		auto wallObj = make_unique<CWall>(pos,w,h);
		press_wall = wallObj.get();
		base.push_back(move(wallObj));

		pos.x = 260; pos.y = WINDOW_HEIGHT - 10; w = 580 - pos.x; h = 10;
		base.push_back(make_unique<CWall>(pos, w, h));
		pos.x = 590; pos.y = WINDOW_HEIGHT - 10; w = 850 - pos.x; h = 10;
		base.push_back(make_unique<CWall>(pos, w, h));
	}

	//仕分け機械生成
	base.push_back(make_unique<CIncinerator>());
	base.push_back(make_unique<CPressmachine>(press_wall));

	//UI生成
	pos = {1000,250};
	base.push_back(make_unique<CScore_Bar>(pos));
	trash_pop_timer = 1200.0f;//初回生成用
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
			trash_count--;
			break;
		case 2://間違い
			G_SCORE -= 5;
			trash_count--;
			break;
		}

	//ゴミを時間経過で出現させる
	trash_pop_timer++;

	//所定個数より多くなったら出現までの時間を伸ばす
	if (trash_count > TRASH_MAX_COUNT / 2)
		trash_pop_max_timer = 3000.0f;//50秒間隔
	else
		trash_pop_max_timer = 1200.0f;//20秒間隔

	//経過時間が出現までの最大時間を過ぎたら
	if (trash_pop_timer > trash_pop_max_timer && !IsMove)
	{
		trash_pop_timer = 0;//初期化

		//ゴミの個数が最大数以下の時
		if (trash_count < TRASH_MAX_COUNT)
		{
			//出現させる個数を最大数ーゴミの個数で算出
			int pop_count = TRASH_MAX_COUNT - trash_count;

			//一度に出現できる個数を制限する
			if (pop_count > trash_max_pop)
				pop_count = trash_max_pop;

			//出現させる
			for (int i = 0; i < pop_count;i++)
			{
				//出現個数を増やす
				trash_count++;
				//交互に出現させ偏りがないようにする
				if (i % 2 == 0)
					base.push_back(make_unique<CCan>(trash_pop_point));
				else
					base.push_back(make_unique<CPaper>(trash_pop_point));
			}
		}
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

	if (CheckHitKey(KEY_INPUT_Y) || G_SCORE < -50) {
		manager->Scene_Change(make_unique<CResult>(manager,false));
		return 0;
	}
	if (CheckHitKey(KEY_INPUT_T) || G_SCORE > 50) {
		manager->Scene_Change(make_unique<CResult>(manager, true));
		return 0;
	}
	return 0;
}

//描画処理
void CGame::Draw()
{
	//オブジェクト個数
	//DrawFormatString(0, 0, GetColor(255, 255, 255), "Object_Count = %d", base.size());
	
	for (auto& obj : base) obj->Draw();
}

CGame::~CGame()
{

}
