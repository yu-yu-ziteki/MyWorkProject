#pragma once
#include "Engine/GameObject.h"
#include "Engine/Input.h"
#include "Engine/Camera.h"
#include "Player.h"
#include "Engine/Text.h"
class CameraController :
    public GameObject
{public:
	CameraController(GameObject* parent);
	~CameraController();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
	float GetAngleY()const{ return angleY_; }
private:
	XMFLOAT3 mousePos_;
	Player* player_;
	Text text_;
	float angleX_;
	float angleY_;
};

