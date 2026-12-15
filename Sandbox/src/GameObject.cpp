#include "hzpch.h"
#include "GameObject.h"

GameObject::GameObject(glm::vec2 pos, glm::vec2 size, glm::vec4 color,int Auto,
	LiteEngine::Ref<LiteEngine::Texture2D> sprite)
	: Position(pos), Size(size), Color(color), Auto(Auto),Sprite(sprite)
{
}

void GameObject::Update(float dt)
{
	bool isMoving = LiteEngine::Input::IsKeyPressed(LE_KEY_W) ||
	                LiteEngine::Input::IsKeyPressed(LE_KEY_A) ||
	                LiteEngine::Input::IsKeyPressed(LE_KEY_S) ||
	                LiteEngine::Input::IsKeyPressed(LE_KEY_D);

	if (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT) && isMoving)
	{
		Position += Velocity * 2.0f * dt;
	}
	else
	{
		Position += Velocity * dt;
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
