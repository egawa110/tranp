#include "DxLib.h"

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_  HINSTANCE hPrevInstance,
	_In_ LPSTR lpCmdLine, _In_ int nShowCmd)
{
	int WINDOW_HEIGHT = 720;
	int WINDOW_WIDO = 1280;
	SetOutApplicationLogValidFlag(false);//ログ出力オフ
	ChangeWindowMode(TRUE); //ウィンドウモード切り替え
	SetGraphMode(WINDOW_WIDO,WINDOW_HEIGHT, 32); //ウィンドウサイズ
	//SetGraphMode(1280, 720, 32); //ウィンドウサイズ

	if (DxLib_Init() == -1) { //DXライブラリ初期化処理
		return -1;			  //エラーが起きたら直ちに終了
	}

	SetDrawScreen(DX_SCREEN_BACK); //描画先を裏画面に変更
	SetWindowText("toranpu"); //ウィンドウの名前

	//画像---------------------
	int gh[2];//背景
	//画像読み込み
	gh[0] = LoadGraph("image\\back.png");
	gh[1] = LoadGraph("image\\card.png");

	int card[65];
	int k = 0;
	int s = 0;
	int map[2];
	int mapx[2];
	int mapy[2];
	int check[2];
	int CK = 0;
	int CK2 = 0;

	bool FLAG[4][13];

	LoadDivGraph("image\\card.png", 13 * 5, 13, 5, 64, 92, card);

	//画像の分割読み込み
	//LoadDivGraph(画像ファイルポインタ、分割総数、横分割数、縦分割数、横サイズ、縦サイズ、保存配列ポインタ)
	//トランプの横サイズ：64、縦サイズ：92
	//13枚横に並べたら８３２

	int mouseX, mouseY;//カーソル位置保存用

	//フラグ処理
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 13; j++)
		{
			FLAG[i][j] = false;
		}
	}

	//ランダム処理
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 13; j++)
		{
			int R = GetRand(51);
			s = card[j + i * 13];
			card[j + i * 13] = card[R];
			card[R] = s;
		}
	}

	while (1) 
	{
		//裏画面のデータを全て削除
		ClearDrawScreen();
		//処理----------------------------------------------------------------
		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < 13; j++)
			{
				int drawX = j * 32;
				int drawY = i * 32;

			}
		}
		//マウスカーソルの位置を取得
		GetMousePoint(&mouseX, &mouseY);

		//画像の描画(位置X、位置Y、グラフィックハンドル、透明度の有効無効)
		//背景
		DrawGraph(0, 0, gh[0], true);


		//画像描画処理
		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < 13; j++)
			{
				DrawGraph(155 + j * 74, 100 + i * 100, card[j+i*13], true);
				if(!FLAG[i][j])
				DrawGraph(155 + j * 74, 100 + i * 100, card[52], true);

			}
		}

		//マウスクリック処理
		for (int h = 0; h < 4; h++)
		{
			for (int g = 0; g < 13; g++)
			{
				if (mouseX >= 155 + g * 74 && mouseY >= 100 + h * 100 &&
					mouseX <= 155 + g * 74 + 64 && mouseY <= 100 + h * 100 + 92)
				{
					if (GetMouseInput() && MOUSE_INPUT_LEFT && k <= 1)
					{
						if (FLAG[h][g] == false)
						{
							FLAG[h][g] = true;
							check[CK] = card[g + h * 13], check[CK2] = card[g + h * 13];
							//map[k] = card[g + h * 13], mapx[k] = g, mapy[k] = h * 13;
							k++;
							
						}
					}
				}
			}
		}
		if (k >= 2)
		{
			if (check[CK] == check[CK2])
			{

			}
			/*if (map[0] % 13 == map[1] % 13)
			{
				k = 0;
			}
			else
			{
				k = 0;
				DrawGraph(155 + mapx[0] * 74, 100 + mapy[0] * 100, card[52], true);
				DrawGraph(155 + mapx[1] * 74, 100 + mapy[1] * 100, card[52], true);

			}*/
		}
		

		//--------------------------------------------------------------------

		ScreenFlip(); //裏画面データを表画面へ反映

		//毎ループ呼び出す。エラーになった場合breakする
		if (ProcessMessage() == -1)break;
		//エスケープキーを押したり、エラーになった場合、breakする
		if (CheckHitKey(KEY_INPUT_ESCAPE))break;
	}

	for (int i = 0; i < 2; i++)
	{
		//画像データ削除
		DeleteGraph(gh[i]);

	}

	WaitKey();	 //キー入力待ち
	DxLib_End(); //DXライブラリ使用の終了処理
	return 0;
}

//0,13,26,39