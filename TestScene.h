#pragma once
#include "Engine/GameObject.h"
#include "Player.h"
#include "Ground.h"
#include "Wall.h"
#include <vector>
#include "CameraController.h"
#include "Enemy.h"
#include "Bullet.h"

//テストシーンを管理するクラス
class TestScene : public GameObject
{
public:
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	TestScene(GameObject* parent);

	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;

private:
		Player* player_;
		Ground* ground_;
		CameraController* cameraController_;
		Enemy* enemy_;
		Bullet* bullet_;
		

};