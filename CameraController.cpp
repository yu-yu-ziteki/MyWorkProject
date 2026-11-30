#include "CameraController.h"
#include "Engine/Text.h"
#include "Player.h"
#include "Engine/Camera.h"
#include "Ground.h"
#include "Engine/Debug.h"

CameraController::CameraController(GameObject* parent)
	:GameObject(parent, "CameraController"), mousePos_(0.0f, 0.0f, 0.0f), angleX_(0.0f), angleY_(0.0f), player_(nullptr)
{
}

CameraController::~CameraController()
{
}

void CameraController::Initialize()
{
	text_.Initialize();
}

void CameraController::Update()
{
	Player* player = (Player*)FindObject("Player");
//回転角度の変数を保持（単位: 度 または ラジアン）
	
	mousePos_ = Input::GetMouseMove();

	angleX_+= mousePos_.y * 0.1f;
	angleY_ += mousePos_.x * 0.1f;

	if (angleX_ > 80.0f)  angleX_ = 80.0f;
	if (angleX_< -80.0f) angleX_ = -80.0f;

	XMFLOAT3 targetPos = player->GetPosition();
	targetPos.y += 2.0f; // プレイヤーの頭の高さに合わせる
	XMMATRIX matRot = XMMatrixRotationRollPitchYaw(XMConvertToRadians(angleX_), XMConvertToRadians(angleY_), 0.0f);
	XMVECTOR vecOffset = XMVector3TransformNormal(XMVectorSet(0.0f, 0.0f, -10.0f, 0.0f),matRot);
	XMFLOAT3 cameraPos;
	XMStoreFloat3(&cameraPos, XMLoadFloat3(&targetPos) + vecOffset);
	Camera::SetTarget(targetPos);
	Camera::SetPosition(cameraPos); 

	/*Ground* pGround = (Ground*)FindObject("Ground");
	if (pGround != nullptr) {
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
	}*/

}

void CameraController::Draw()
{
	//text_.Draw(20, 20, "X = ");
	//text_.Draw(80, 20, angleX_);
	//text_.Draw(20, 50, "Y = ");
	//text_.Draw(80, 50, angleY_);
}

void CameraController::Release()
{
	text_.Release();
}
