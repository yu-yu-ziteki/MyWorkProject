#include "Player.h"
#include "Engine/Model.h"
#include "Engine/Camera.h"
#include "Engine/Input.h"
#include "Engine/SphereCollider.h"
#include "Ground.h"
#include "Engine/Debug.h"
#include "Wall.h"


Player::Player(GameObject* parent)
	:GameObject(parent, "Player"), hModel_(-1)
{
	transform_.position_ = XMFLOAT3(0.0f,10.0f,0.0f);
}

Player::~Player()
{
}

void Player::Initialize()
{
	hModel_ = Model::Load("Player.fbx");
	AddCollider(new SphereCollider(XMFLOAT3(0.0f, 0.5f, 0.0f), 0.5f));
	//AddCollider(new SphereCollider(XMFLOAT3(0.0f, 1.5f, 0.0f), 0.5f));

}

void Player::Update()
{
	XMFLOAT3 pos = transform_.position_;
	float moveX = 0.0f;
	float moveZ = 0.0f;

	if (Input::IsKey(DIK_W)) moveZ += 0.1f;
	if (Input::IsKey(DIK_S)) moveZ -= 0.1f;
	if (Input::IsKey(DIK_A)) moveX -= 0.1f;
	if (Input::IsKey(DIK_D)) moveX += 0.1f;

	Ground* pGround = (Ground*)FindObject("Ground");
	if (pGround != nullptr)
	{
		int hMapModel = pGround->GetModelHandle();
		float playerRadius = 0.5f; // プレイヤーの体の厚み（半径）

		// X軸方向の壁・柱判定
		if (moveX != 0.0f)
		{
			RayCastData rayX;
			rayX.start = pos;
			rayX.start.y += 0.5f;
			rayX.dir = { (moveX > 0.0f) ? 1.0f : -1.0f, 0.0f, 0.0f };

			Model::RayCast(hMapModel, &rayX);
			if (!rayX.hit || rayX.dist > playerRadius)
			{
				pos.x += moveX;
			}
		}

		// Z軸方向の壁・柱判定
		if (moveZ != 0.0f)
		{
			RayCastData rayZ;
			rayZ.start = pos;
			rayZ.start.y += 0.5f;
			rayZ.dir = { 0.0f, 0.0f, (moveZ > 0.0f) ? 1.0f : -1.0f };

			Model::RayCast(hMapModel, &rayZ);
			if (!rayZ.hit || rayZ.dist > playerRadius)
			{
				pos.z += moveZ;
			}
		}

		//落下と床への接地判定
		pos.y -= 0.1f;

		RayCastData rayDown;
		rayDown.start = pos;
		rayDown.start.y += 0.5f; // 柱のてっぺんに当たらない高さから真下へ
		rayDown.dir = { 0.0f, -1.0f, 0.0f };

		Model::RayCast(hMapModel, &rayDown);
		if (rayDown.hit)
		{
			pos.y = rayDown.start.y - rayDown.dist;
		}
	}

	transform_.position_ = pos;
}

void Player::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Player::Release()
{
}

void Player::OnCollision(GameObject* pTarget)
{
	/*if (pTarget->GetObjectName() == "Wall")
	{
		XMFLOAT3 targetPos = pTarget->GetPosition();
		Wall* wall_;
		XMFLOAT3 pSize = wall_->GetSize();

	}*/
}
