#include "Bullet.h"
#include "Engine/Model.h"
#include "Engine/Debug.h"
#include "Engine/Direct3D.h"
#include "Engine/FbxParts.h"
#include "Engine/Camera.h"
#include "Player.h"

Bullet::Bullet(GameObject* parent)
	:GameObject(parent, "Bullet"), hModel_(-1), flameCount_(0), pGlow_(nullptr), lightPos_(0.0f, 0.0f, 0.0f)
{
}

Bullet::~Bullet()
{
}

void Bullet::Initialize()
{
	pGlow_ = new BillBoard;
	pGlow_->Load("Glow.png");
	hModel_ = Model::Load("Bullet.fbx");
	transform_.position_ = { 1.0f,1.0f, 1.0f };
	randX_ = static_cast<float>(rand() % 20);
	randZ_ = static_cast<float> (rand() % 20 - 5);
	transform_.position_ = { randX_, 3.0f, randZ_ };
	lightPos_ = transform_.position_;
}

void Bullet::Update()
{

	transform_.position_.x -= 0.05f;
	lightPos_ = transform_.position_;
	FbxParts::AddPointLight(
		lightPos_,
		{ 5.0f, 1.0f, 5.0f, 0.0f },
		10.0f
	);
}

void Bullet::Draw()
{
	Direct3D::SetShader(Direct3D::SHADER_MY_3D);
	FbxParts::SetEmissive(XMFLOAT4(5.0f, 1.0f, 5.0f, 0.0f));

	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);

	FbxParts::SetEmissive(XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f)); //他のオブジェクトに影響を与えないように元に戻す

	// 光の描画
	if (pGlow_) 
	{
		Direct3D::SetShader(Direct3D::SHADER_BILLBOARD);
		Direct3D::SetBlendMode(Direct3D::BLEND_ADD);

		XMMATRIX matScale = XMMatrixScaling(1.5f, 1.5f, 1.0f);
		XMMATRIX matTranslate = XMMatrixTranslation(lightPos_.x, lightPos_.y, lightPos_.z);
		XMMATRIX matWorld = matScale * Camera::GetBillboardMatrix() * matTranslate;

		pGlow_->Draw(matWorld, XMFLOAT4(5.0f, 1.0f, 5.0f, 1.0f));

		// シェーダーとブレンドモードを元に戻す
		Direct3D::SetShader(Direct3D::SHADER_MY_3D);
		Direct3D::SetBlendMode(Direct3D::BLEND_DEFAULT);
	}

}

void Bullet::Release()
{
	if (pGlow_) {
		pGlow_->Release();
		delete pGlow_;
		pGlow_ = nullptr;

	}
}
