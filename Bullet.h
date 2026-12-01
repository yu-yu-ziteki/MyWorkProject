#pragma once
#include "Engine/GameObject.h"
#include "Engine/BillBoard.h"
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
     float randY_;
    float randZ_;
    BillBoard* pGlow_;
};

