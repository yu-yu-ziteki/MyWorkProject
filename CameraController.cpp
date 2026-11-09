#include "CameraController.h"

CameraController::CameraController(GameObject* parent)
	:GameObject(parent, "CameraController"), mousePos_(0.0f, 0.0f, 0.0f)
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
	mousePos_ = Input::GetMousePosition();
}

void CameraController::Draw()
{
	text_.Draw(100, 10, mousePos_.x);
	text_.Draw(100, 20, mousePos_.y);
	text_.Draw(100, 30, mousePos_.z);

}
