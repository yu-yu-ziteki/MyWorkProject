#include "Player.h"
#include "Engine/Model.h"
#include "Engine/Camera.h"
#include "Engine/Input.h"
#include "Engine/SphereCollider.h"
#include "Ground.h"
#include "Engine/Debug.h"
#include "CameraController.h"


Player::Player(GameObject* parent)
	:GameObject(parent, "Player"), hModel_(-1)
{
	transform_.position_ = XMFLOAT3(0.0f,0.0f,0.0f);
}

Player::~Player()
{
}

void Player::Initialize()
{
	hModel_ = Model::Load("Player.fbx");
	/*AddCollider(new SphereCollider(XMFLOAT3(0.0f, 0.5f, 0.0f), 0.5f));*/
	//AddCollider(new SphereCollider(XMFLOAT3(0.0f, 1.5f, 0.0f), 0.5f));

}

void Player::Update()
{

	XMFLOAT3 pos = transform_.position_;

	float inputX = 0.0f;
	float inputZ = 0.0f;

	if (Input::IsKey(DIK_W)) inputZ += 0.1f;
	if (Input::IsKey(DIK_S)) inputZ -= 0.1f;
	if (Input::IsKey(DIK_A)) inputX -= 0.1f;
	if (Input::IsKey(DIK_D)) inputX += 0.1f;

	float moveX = 0.0f;
	float moveZ = 0.0f;

	if (inputX != 0.0f || inputZ != 0.0f)
	{
		XMVECTOR vecInput = XMVector3Normalize(XMVectorSet(inputX, 0.0f, inputZ, 0.0f));

		float camAngleY = 0.0f;

		CameraController* camCon = (CameraController*)FindObject("CameraController");
		if (camCon != nullptr) {
			camAngleY = camCon->GetAngleY();
		}
		XMMATRIX matRotY = XMMatrixRotationY(XMConvertToRadians(camAngleY));
		XMVECTOR vecMove = XMVector3TransformNormal(vecInput, matRotY);

		float speed = 0.2f;
		moveX = XMVectorGetX(vecMove) * speed;
		moveZ = XMVectorGetZ(vecMove) * speed;

		float targetAngle = XMConvertToDegrees(atan2f(moveX, moveZ));
		transform_.rotate_.y = targetAngle;
	}


	Ground* pGround = (Ground*)FindObject("Ground");
	if (pGround != nullptr)
	{
		int hMapModel = pGround->GetModelHandle();
		float playerRadius = 0.5f;

		if (moveX != 0.0f)
		{
			RayCastData rayX;
			rayX.start = pos;
			rayX.start.y += 1.0f;
			rayX.dir = { (moveX > 0.0f) ? 1.0f : -1.0f, 0.0f, 0.0f };
			rayX.dist = 99999.0f;
			rayX.hit = FALSE;

			Model::RayCast(hMapModel, &rayX);
			if (!rayX.hit || rayX.dist > playerRadius)
			{
				pos.x += moveX;
			}
		}

		if (moveZ != 0.0f)
		{
			RayCastData rayZ;
			rayZ.start = pos;
			rayZ.start.y += 1.0f; 
			rayZ.dir = { 0.0f, 0.0f, (moveZ > 0.0f) ? 1.0f : -1.0f };
			rayZ.dist = 99999.0f;
			rayZ.hit = FALSE;

			Model::RayCast(hMapModel, &rayZ);
			if (!rayZ.hit || rayZ.dist > playerRadius)
			{
				pos.z += moveZ;
			}
		}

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

void Player::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Player::Release()
{
}

void Player::OnCollision(GameObject* pTarget)
{
}
