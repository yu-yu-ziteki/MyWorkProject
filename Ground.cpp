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
	hModel_ = Model::Load("Map.fbx");
	AddCollider(new BoxCollider(XMFLOAT3(0.0f, -0.5f, 0.0f), XMFLOAT3(20.0f, 1.0f, 20.0f)));
 
	AddCollider(new BoxCollider(XMFLOAT3(-7.0f, 3.0f, 0.0f), XMFLOAT3(1.0f, 6.0f, 20.0f)));
	//AddCollider(new BoxCollider(XMFLOAT3()))

	AddCollider(new BoxCollider(XMFLOAT3(3.0f, 2.0f, 3.0f), XMFLOAT3(1.5f, 5.0f, 1.5f))); 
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
