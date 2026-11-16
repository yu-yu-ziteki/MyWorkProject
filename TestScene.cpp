#include "TestScene.h"
#include "Player.h"
#include "Engine/Camera.h"
#include "Ground.h"
#include "Wall.h"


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
	struct WallInfo {
		XMFLOAT3 position;
		XMFLOAT3 size;
	};
	/*std::vector<WallInfo> wallInfos = {
		{XMFLOAT3(-7.0f, 3.0f, 0.0f),	XMFLOAT3(1.0f, 6.0f, 20.0f)},
		{XMFLOAT3(0.0f, 3.0f, 7.0f),	XMFLOAT3(20.0f, 6.0f, 1.0f)},
		{XMFLOAT3(4.1f, 2.0f, 3.0f),	XMFLOAT3(1.5f, 5.0f, 1.5f)},
		{XMFLOAT3(-2.5f,1.0f, 4.0f),	XMFLOAT3(1.5f, 3.0f, 1.5f)},
		{XMFLOAT3(5.7f, 2.0f, -4.0f),	XMFLOAT3(1.5f, 7.0f, 1.5f)},
		{XMFLOAT3(-4.0f, 2.0f, -7.5f),	XMFLOAT3(1.5f, 4.0f, 1.5f)}
	};*/
	Instantiate<CameraController>(this);

	/*for (const auto& info : wallInfos) {
		Wall* wall = new Wall(this, info.position, info.size);
		this->PushBackChild(wall);
		wall->Initialize();

		walls_.push_back(wall);
	}*/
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
