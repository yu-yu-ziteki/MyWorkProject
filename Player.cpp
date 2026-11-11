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
	transform_.position_ = XMFLOAT3(0.0f,2.0f,0.0f);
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
	if (Input::IsKey(DIK_W)) pos.z += 0.1f;
	if (Input::IsKey(DIK_S)) pos.z -= 0.1f;
	if (Input::IsKey(DIK_A)) pos.x -= 0.1f;
	if (Input::IsKey(DIK_D)) pos.x += 0.1f;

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
	if (pTarget->GetObjectName() == "Wall")
	{
		XMFLOAT3 targetPos = pTarget->GetPosition();
		Wall* wall_;
		XMFLOAT3 pSize = wall_->GetSize();

	}
}
