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
	hModel_ = Model::Load("map_re.fbx");
	//AddCollider(new BoxCollider(XMFLOAT3(0.0f, -0.5f, 0.0f), XMFLOAT3(20.0f, 1.0f, 20.0f)));//床
	transform_.scale_ = XMFLOAT3(10.0f, 10.0f, 10.0f);
	transform_.position_ = XMFLOAT3(0.0f, -10.0f, 0.0f);
 
	//AddCollider(new BoxCollider(XMFLOAT3(-7.0f, 3.0f, 0.0f), XMFLOAT3(1.0f, 6.0f, 20.0f)));//壁
	//AddCollider(new BoxCollider(XMFLOAT3(0.0f, 3.0f, 7.0f), XMFLOAT3(20.0f, 6.0f, 1.0f)));

	//AddCollider(new BoxCollider(XMFLOAT3(4.1f, 2.0f, 3.0f), XMFLOAT3(1.5f, 5.0f, 1.5f))); //柱GameObject
	//AddCollider(new BoxCollider(XMFLOAT3(-2.5f,1.0f, 4.0f), XMFLOAT3(1.5f, 3.0f, 1.5f)));
	//AddCollider(new BoxCollider(XMFLOAT3(5.7f, 2.0f, -4.0f), XMFLOAT3(1.5f, 7.0f, 1.5f)));
	//AddCollider(new BoxCollider(XMFLOAT3(-4.0f, 2.0f, -7.5f), XMFLOAT3(1.5f, 4.0f, 1.5f)));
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
