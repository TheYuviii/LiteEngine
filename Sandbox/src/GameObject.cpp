#include "hzpch.h"
#include "GameObject.h"

GameObject::GameObject(glm::vec2 pos, glm::vec2 size, glm::vec4 color, int Auto,
                       LiteEngine::Ref<LiteEngine::Texture2D> sprite)
    : Position(pos), Size(size), Color(color), Auto(Auto), Sprite(sprite)
{
}

void GameObject::Update(float dt)
{

   
        Position += Velocity  * dt;
    
   

    float speed = glm::length(Velocity);
    if (Auto == 1 && speed > 0.01f)
    {
        float newSpeed = std::max(0.0f, speed - 50.0f * dt);
        Velocity = (Velocity / speed) * newSpeed;
    }
    else if (Auto == 1)
    {
        Velocity = { 0.0f, 0.0f };
    }
}

void GameObject::Draw()
{
    if (!Active)
        return;

    if (Sprite)
        LiteEngine::Renderer2D::DrawQuad(Position, Size, Sprite);
    else
        LiteEngine::Renderer2D::DrawQuad(Position, Size, Color);
}
