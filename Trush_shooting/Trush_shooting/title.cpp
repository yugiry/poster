#include "title.h"
#include "function.h"
#include "game.h"

int G_SCORE = 0;

CTitle::CTitle(CManager* p) :CScene(p) {
	image = LoadGraph("image\\Title.png");
}

int CTitle::UpDate() {
	if (CheckHitKey(KEY_INPUT_RETURN)) {
		manager->Scene_Change(make_unique<CGame>(manager));
		return 0;
	}

	return 0;
}

void CTitle::Draw() {
	DrawGraph(0, 0, image, false);
	SetFontSize(64);
	DrawString(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, "Push To ENTER", 0x000000);
	SetFontSize(16);
}