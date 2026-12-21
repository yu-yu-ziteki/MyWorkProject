#include "TestScene.h"
#include "Player.h"
#include "Engine/Camera.h"
#include "Ground.h"
#include "CameraController.h"
#include "Engine/FbxParts.h"

//コンストラクタ
TestScene::TestScene(GameObject * parent)
	: GameObject(parent, "TestScene"), player_(nullptr), ground_(nullptr),cameraController_(nullptr)
{
	
}

//初期化
void TestScene::Initialize()
{
	player_ = Instantiate<Player>(this);
	XMFLOAT3 pPos = player_->GetPosition();
	ground_ = Instantiate<Ground>(this);	
	Instantiate<CameraController>(this);
	enemy_ = Instantiate<Enemy>(this);
	for (int i = 0; i < 5; i++) {
		bullet_ = Instantiate<Bullet>(this);
	}
}

//更新
void TestScene::Update()
{
	FbxParts::ClearPointLights();
}

//描画
void TestScene::Draw()
{
}

//開放
void TestScene::Release()
{
}
