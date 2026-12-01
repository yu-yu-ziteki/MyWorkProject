#include "Bullet.h"
#include "Engine/Model.h"
#include "Engine/Debug.h"
#include "Engine/Direct3D.h"
#include "Engine/Camera.h"


Bullet::Bullet(GameObject* parent)
	:GameObject(parent,"Bullet"), hModel_(-1), pGlow_(nullptr)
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
	pGlow_ - new BillBoard;
	pGlow_->Load("Glow.png");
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
	if (pGlow_)
	{
		Direct3D::SetShader(Direct3D::SHADER_BILLBOARD);
			Direct3D::SetBlendMode(Direct3D::BLEND_ADD);

			// 弾の位置に合わせてカメラを向く行列を作成
			XMMATRIX matScale = XMMatrixScaling(1.5f, 1.5f, 1.0f);
		XMMATRIX matTrans = XMMatrixTranslation(transform_.position_.x, transform_.position_.y, transform_.position_.z);
		XMMATRIX matWorld = matScale * Camera::GetBillboardMatrix() * matTrans;

			// 発光色（RGBA）を指定して描画（例：オレンジ光）
			pGlow_->Draw(matWorld, XMFLOAT4(1.0f, 0.4f, 0.1f, 1.0f));

			// ③ 必ず元の3D描画設定に戻す
			Direct3D::SetShader(Direct3D::SHADER_3D);
			Direct3D::SetBlendMode(Direct3D::BLEND_DEFAULT);
	}
}

void Bullet::Release()
{
}
