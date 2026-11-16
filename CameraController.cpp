#include "CameraController.h"
#include "Engine/Text.h"
#include "Player.h"

CameraController::CameraController(GameObject* parent)
	:GameObject(parent, "CameraController"), mousePos_(0.0f, 0.0f, 0.0f), angleX_(0.0f), angleY_(0.0f)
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
	angleX_ = 0.0f;
	angleY_= 0.0f;
	
	mousePos_ = Input::GetMousePosition();

	angleX_+= mousePos_.x * 0.1f;
	angleY_ += mousePos_.y * 0.1f;

	if (angleX_ > 80.0f)  angleX_ = 80.0f;
	if (angleX_< -80.0f) angleX_ = -80.0f;

	XMFLOAT3 targetPos = player->GetPosition();
	targetPos.y += 2.0f; // プレイヤーの頭の高さに合わせる
	XMMATRIX matRot = XMMatrixRotationRollPitchYaw(
							  XMConvertToRadians(angleY_), 
							  XMConvertToRadians(angleX_), 0.0f);
	XMVECTOR vecOffset = XMVector3TransformNormal(
						 XMVectorSet(0.0f, 0.0f, -5.0f, 0.0f),matRot);
}

void CameraController::Draw()
{
	text_.Draw(20, 20, "X = ");
	text_.Draw(80, 20, angleX_);
	text_.Draw(20, 50, "Y = ");
	text_.Draw(80, 50, angleY_);
}

void CameraController::Release()
{
	text_.Release();
}
