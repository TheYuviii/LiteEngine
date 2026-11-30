#pragma once
#include "LiteEngine.h"

class Game : public LiteEngine::Layer
{
public:
	Game();

	void OnUpdate(LiteEngine::Timestep ts) override;

private:
	LiteEngine::OrthographicCamera m_Camera;
	glm::vec2 m_Position;
	glm::vec2 m_Size;
	glm::vec4 m_Color;
	glm::vec2 n_Position;
	glm::vec2 n_Size;
	glm::vec4 n_Color;
	glm::vec2 n1_Position;
	glm::vec2 n1_Size;
	glm::vec4 n1_Color;
	glm::vec2 n2_Position;
	glm::vec2 n2_Size;
	glm::vec4 n2_Color;
	float m_Speed;
	bool rspace;
	bool bspace;
	bool gspace;
	int toggle0, toggleT, toggleY, toggleA, toggleD,toggleS,toggleW;
	int Auto,fcount;
	int L, U;
};