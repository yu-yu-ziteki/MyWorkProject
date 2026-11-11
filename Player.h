#pragma once
#include "Engine/GameObject.h"
#include "Ground.h"
class Player :
    public GameObject
{
public:
    Player(GameObject* parent);
    ~Player();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* pTarget) override;

private:
    int hModel_;
    Ground* ground_;
};

