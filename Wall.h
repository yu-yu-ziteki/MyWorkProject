#pragma once
#include "Engine/GameObject.h"
#include "Engine/BoxCollider.h"


class Wall :
    public GameObject
{public:
    Wall(GameObject* parent, XMFLOAT3 position, XMFLOAT3 size);
    ~Wall();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    XMFLOAT3 GetSize() const{ return size_; }

private:
    XMFLOAT3 position_;
    XMFLOAT3 size_;
};

