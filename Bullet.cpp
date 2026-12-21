#include "Bullet.h"
#include "Engine/Model.h"
#include "Engine/Debug.h"
#include "Engine/Direct3D.h"
#include "Engine/FbxParts.h"

Bullet::Bullet(GameObject* parent)
	:GameObject(parent, "Bullet"), hModel_(-1), flameCount_(0)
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
	lightPos_ = transform_.position_;
	lightPos_.y += 2.5f;
	lightPos_.z -= 3.0f;
}

void Bullet::Update()
{
	FbxParts::ClearPointLights();
	FbxParts::AddPointLight(
		lightPos_,
		{ 1.2f, 1.2f, 0.3f, 1.0f },
		10.0f
	);
}

void Bullet::Draw()
{
	Direct3D::SetShader(Direct3D::SHADER_MY_3D);
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);

}

void Bullet::Release()
{
}
