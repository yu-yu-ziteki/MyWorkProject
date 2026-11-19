#include "Ground.h"
#include "Engine/Model.h"
#include "Engine/BoxCollider.h"

Ground::Ground(GameObject* parent)
	:GameObject(parent, "Ground"), hModel_(-1)
{
}

Ground::~Ground()
{
}

void Ground::Initialize()
{
	hModel_ = Model::Load("MapMap_re.fbx");
	//AddCollider(new BoxCollider(XMFLOAT3(0.0f, -0.5f, 0.0f), XMFLOAT3(20.0f, 1.0f, 20.0f)));//床
	transform_.scale_ = XMFLOAT3(1.0f, 1.0f, 1.0f);
	transform_.position_ = XMFLOAT3(0.0f, 0.0f, 0.0f);
	transform_.Calclation();
	Model::SetTransform(hModel_, transform_);
}

void Ground::Update()
{
}

void Ground::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Ground::Release()
{
}
