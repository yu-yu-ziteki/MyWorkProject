#include "Wall.h"
#include "Engine/BoxCollider.h"

Wall::Wall(GameObject* parent, XMFLOAT3 position, XMFLOAT3 size)
	:GameObject(parent, "Wall"), position_(position), size_(size)
{
}

Wall::~Wall()
{
}

void Wall::Initialize()
{
	AddCollider(new BoxCollider(position_, size_));
}

void Wall::Update()
{
}

void Wall::Draw()
{
}

void Wall::Release()
{
}
