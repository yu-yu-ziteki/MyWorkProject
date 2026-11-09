#pragma once
#include "Engine/GameObject.h"
#include "Engine/Input.h"
#include "Engine/Camera.h"
#include "Player.h"
#include "Engine/Text.h"
class CameraController :
    public GameObject
{
	CameraController(GameObject* parent);
	~CameraController();
	void Initialize() override;
	void Update() override;
	void Draw() override;

private:
	XMFLOAT3 mousePos_;
	Player* player_;
	Text text_;
};

