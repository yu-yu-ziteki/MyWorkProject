#include "Enemy.h"
#include "Engine/Model.h"
#include "Engine/Debug.h"

Enemy::Enemy(GameObject* parent)
	:GameObject(parent, "Enemy"), hModel_(-1)
{
}

Enemy::~Enemy()
{
}

void Enemy::Initialize()
{
	hModel_ = Model::Load("Enemy.fbx");
	
}

void Enemy::Update()
{
	XMFLOAT3 pos = transform_.position_;

	pos.x += 0.01f;
	Ground* pGround = (Ground*)FindObject("Ground");
	if (pGround != nullptr) {
		int hMapModel = pGround->GetModelHandle();
		float enemyRadius = 0.5f;
		pos.y -= 0.1f;
		RayCastData rayDown;
		rayDown.start = pos;
		rayDown.start.y += 2.0f;
		rayDown.dir = { 0.0f, -1.0f, 0.0f };
		rayDown.dist = 99999.0f;
		rayDown.hit = FALSE;

		Model::RayCast(hMapModel, &rayDown);
		if (rayDown.hit)
		{
			float groundY = rayDown.start.y - rayDown.dist;

			Debug::Log("Hit! groundY = ");
			Debug::Log(groundY, true);

			if (pos.y <= groundY)
			{
				pos.y = groundY;
			}
		}
		else {
			Debug::Log("No hit!", true);

		}
	}
	transform_.position_ = pos;
}

void Enemy::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Enemy::Release()
{
}
