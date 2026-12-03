#include "Bullet.h"
#include "Engine/Model.h"
#include "Engine/Debug.h"
#include "Engine/Direct3D.h"
#include "Engine/Camera.h"
#include "Engine/VFX.h"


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
}

void Bullet::Update()
{
	XMFLOAT3 pos = transform_.position_;
	flameCount_++;
    if (flameCount_ % 3 == 0) {
        pos.x += 0.1f;
        EmitterData data;
        data.textureFileName = "glow.png"; // ※Assetsにある画像名（なければ一旦 "char.png" でテスト）
        data.position = transform_.position_;
        data.positionRnd = XMFLOAT3(0.0f, 0.0f, 0.0f);
        data.direction = XMFLOAT3(0.0f, 1.0f, 0.0f);
        data.directionRnd = XMFLOAT3(0.0f, 0.0f, 0.0f);
        data.speed = 0.0f;
        data.speedRnd = 0.0f;
        data.accel = 1.0f;
        data.gravity = 0.0f;
        data.color = XMFLOAT4(1.0f, 0.3f, 0.8f, 1.0f);       // 発光色（ピンク紫）
        data.deltaColor = XMFLOAT4(0.0f, 0.0f, 0.0f, -0.1f); // すぐ消えるようにフェード
        data.rotate = XMFLOAT3(0.0f, 0.0f, 0.0f);
        data.rotateRnd = XMFLOAT3(0.0f, 0.0f, 0.0f);
        data.spin = XMFLOAT3(0.0f, 0.0f, 0.0f);
        data.size = XMFLOAT2(1.5f, 1.5f);                    // 光の大きさ
        data.sizeRnd = XMFLOAT2(0.0f, 0.0f);
        data.scale = XMFLOAT2(0.95f, 0.95f);
        data.lifeTime = 10;                                  // 10フレームで消える
        data.delay = 0;
        data.number = 1;
        data.isBillBoard = true;

        VFX::Start(data);

    }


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
