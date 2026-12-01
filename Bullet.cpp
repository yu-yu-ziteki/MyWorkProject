#include "Bullet.h"
#include "Engine/Model.h"
#include "Engine/Debug.h"

Bullet::Bullet(GameObject* parent)
	:GameObject(parent,"Bullet"), hModel_(-1)
{
}

Bullet::~Bullet()
{
}

void Bullet::Initialize()
{
	hModel_ = Model::Load("Bullet.fbx");
	transform_.position_ = { 1.0f,1.0f, 1.0f };
	randY_ = static_cast<float>(rand() % 20);
	randZ_ = static_cast<float> (rand() % 20 - 5);
	transform_.position_ = { 10.0f, randY_, randZ_ };
}

void Bullet::Update()
{
	XMFLOAT3 pos = transform_.position_;






	transform_.position_ = pos;
}

void Bullet::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Bullet::Release()
{
}
