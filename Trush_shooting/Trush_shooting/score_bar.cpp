#include "score_bar.h"

CScore_Bar::CScore_Bar(Point p)
{
	pos = p;
	m_gauge_percent = 0.5f;//初期は中央で設定

	//画像設定
	m_image_wither_tree = LoadGraph("image\\tree_withered.png");

	m_image_lived_tree = LoadGraph("image\\tree.png");
}

int CScore_Bar::Action(const ObjList& base ,ObjList& add_base)
{
	//ゲージの中央値からの増減量で計算する
	m_gauge_percent = 1.0f - m_gauge_point + (float)G_SCORE / 1000;//ゲージの中央値(0.5) + スコア量(/1000で少数に設定)
	m_gauge_size = (pos.y + m_gauge_height) - m_gauge_height * m_gauge_percent;//ゲージ終端 - ゲージの長さ * 比率

	return 0;
}

void CScore_Bar::Draw()
{
	//ゲージの灰色部分
	DrawBox(pos.x, pos.y, pos.x + m_gauge_width, pos.y + m_gauge_height, 0xaaaaaa, true);

	//ゲージの緑色部分
	DrawBox(pos.x, m_gauge_size, pos.x + m_gauge_width, pos.y + m_gauge_height, 0x00d400, true);

	//中心線を表示
	DrawLine(pos.x, pos.y + m_gauge_height / 2, pos.x + m_gauge_width / 3, pos.y + m_gauge_height / 2, 0xff0000, 4);

	//枯れ木の画像
	DrawGraph(pos.x - 128 / 4, pos.y + m_gauge_height, m_image_wither_tree, true);

	//生きた木の画像
	DrawGraph(pos.x - 128 / 4, pos.y - 148, m_image_lived_tree, true);

	SetFontSize(24);
	//スコア表示
	DrawFormatString(WINDOW_WIDTH - 300, 20, 0xffffff, "Score : %d", G_SCORE);
}