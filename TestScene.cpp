#include "TestScene.h"
#include "Player.h"
#include "Engine/Camera.h"
#include "Ground.h"


//コンストラクタ
TestScene::TestScene(GameObject * parent)
	: GameObject(parent, "TestScene"), player_(nullptr), ground_(nullptr)
{
	
}

//初期化
void TestScene::Initialize()
{
	player_ = Instantiate<Player>(this);
	XMFLOAT3 pPos = player_->GetPosition();
	ground_ = Instantiate<Ground>(this);
	pPos.y += 2.0f;
	Camera::SetTarget(pPos);
	
}

//更新
void TestScene::Update()
{
	XMFLOAT3 pPos = player_->GetPosition();
	Camera::SetPosition(XMFLOAT3(pPos.x, pPos.y + 5.0f, pPos.z - 10.0f));
	Camera::SetTarget(XMFLOAT3(pPos.x, pPos.y + 2.0f, pPos.z));
}

//描画
void TestScene::Draw()
{
}

//開放
void TestScene::Release()
{
}
