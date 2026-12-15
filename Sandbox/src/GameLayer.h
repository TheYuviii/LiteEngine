#pragma once

#include <LiteEngine.h>
#include "GameObject.h"

class GameLayer : public LiteEngine::Layer
{
public:
	GameLayer();
	virtual ~GameLayer() = default;

	virtual void OnAttach() override;
	virtual void OnDetach() override {}

	virtual void OnUpdate(LiteEngine::Timestep ts) override;
	virtual void OnEvent(LiteEngine::Event& e) override;


	void Collision(GameObject* Obj, std::vector<GameObject>& m_Objects);

private:
	LiteEngine::OrthographicCamera m_Camera;

	GameObject m_Player;
	GameObject ball;
	std::vector<GameObject> m_Objects;

	bool Pause = false;
	bool Drag = false;
	glm::vec2 Start = { 0.0f, 0.0f };
	glm::vec2 mousepos = { 0.0f, 0.0f };
};
