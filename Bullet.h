#pragma once
#include "Engine/GameObject.h"
#include "Engine/BillBoard.h"
#include "Player.h"
class Bullet :
    public GameObject
{
public:
    Bullet(GameObject *parent);
    ~Bullet();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;

private:
    int hModel_;
     float randX_;
    float randZ_;
	int flameCount_;
    XMFLOAT3 lightPos_;
    BillBoard* pGlow_;
    Player* player_;
};

