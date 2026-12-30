#include "hzpch.h"
#include "GameLayer.h"

GameLayer::GameLayer()
	: Layer("GameLayer"),
	m_CameraController(1280.0f / 720.0f, true),
	m_UICamera(0.0f, 1280.0f, 720.0f, 0.0f)
{
}

void GameLayer::OnAttach()
{
	mmenu = LiteEngine::Texture2D::Create("assets/textures/assignment_assets/main_menu.png");
	lmenu = LiteEngine::Texture2D::Create("assets/textures/assignment_assets/level_selection.png");
	pmenu = LiteEngine::Texture2D::Create("assets/textures/assignment_assets/pause_menu.png");
	opmenu = LiteEngine::Texture2D::Create("assets/textures/assignment_assets/pause_options.png");

	m_Player = GameObject({ 200.0f, 360.0f }, { 70.0f, 70.0f }, { 0.2f, 0.8f, 1.0f, 1.0f });
	level = 1;
	prev_lvl = 1;

	m_Objects.clear();
	menu_head = GameObject({ 640.0f, 200.0f }, { (float)mmenu->GetWidth() * 0.3f, (float)mmenu->GetHeight() * 0.3f }, { 1.0f, 1.0f, 1.0f, 1.0f }, mmenu);
	menu_opt = GameObject({ 640.0f, 450.0f }, { (float)lmenu->GetWidth() * 0.3f, (float)lmenu->GetHeight() * 0.3f }, { 1.0f, 1.0f, 1.0f, 1.0f }, lmenu);

	std::vector<GameObject> a(4, GameObject({ 640.0f, 200.0f }, { (float)mmenu->GetWidth(), (float)mmenu->GetHeight() }, { 1.0f, 1.0f, 1.0f, 1.0f }));
	m_Objects = a;

	LoadLevel(level);
}

void GameLayer::LoadLevel(int newLevel)
{
	// use this for level specific objects
	switch (newLevel)
	{
	case 1:
	{
		menu_head = GameObject({ 640.0f, 200.0f }, { (float)mmenu->GetWidth() * 0.3f, (float)mmenu->GetHeight() * 0.3f }, { 1.0f, 1.0f, 1.0f, 1.0f }, mmenu);
		menu_opt = GameObject({ 640.0f, 450.0f }, { (float)lmenu->GetWidth() * 0.3f, (float)lmenu->GetHeight() * 0.3f }, { 1.0f, 1.0f, 1.0f, 1.0f }, lmenu);
		break;
	}
	case 2:
	{
		m_Player.Position = { 200.0f, 360.0f };
		m_Player.Velocity = { 0.0f, 0.0f };
		m_Player.Color = { 1.0f, 0.0f, 0.0f, 1.0f };
		m_Objects[0] = GameObject({ 200.0f, 200.0f }, { 80.0f, 80.0f }, { 0.3f, 0.9f, 0.4f, 1.0f });
		m_Objects[1] = GameObject({ 1080.0f, 520.0f }, { 80.0f, 80.0f }, { 0.3f, 0.9f, 0.4f, 1.0f });
		m_Objects[2] = GameObject({ 200.0f, 520.0f }, { 80.0f, 80.0f }, { 0.3f, 0.9f, 0.4f, 1.0f });
		m_Objects[3] = GameObject({ 1080.0f, 200.0f }, { 80.0f, 80.0f }, { 0.3f, 0.9f, 0.4f, 1.0f });
		break;
	}
	case 3:
	{
		m_Player.Position = { 200.0f, 360.0f };
		m_Player.Velocity = { 0.0f, 0.0f };
		m_Player.Color = { 1.0f, 0.0f, 0.0f, 1.0f };
		m_Objects[0] = GameObject({ 200.0f, 200.0f }, { 80.0f, 80.0f }, { 0.0f, 0.0f, 0.4f, 1.0f });
		m_Objects[1] = GameObject({ 1080.0f, 520.0f }, { 80.0f, 80.0f }, { 0.0f, 0.0f, 0.4f, 1.0f });
		m_Objects[2] = GameObject({ 200.0f, 520.0f }, { 80.0f, 80.0f }, { 0.0f, 0.0f, 0.4f, 1.0f });
		m_Objects[3] = GameObject({ 1080.0f, 200.0f }, { 80.0f, 80.0f }, { 0.0f, 0.0f, 0.4f, 1.0f });
		break;
	}
	case 4:
	{
		menu_head = GameObject({ 640.0f, 200.0f }, { (float)pmenu->GetWidth() * 0.3f, (float)pmenu->GetHeight() * 0.3f }, { 1.0f, 1.0f, 1.0f, 1.0f }, pmenu);
		menu_opt = GameObject({ 640.0f, 450.0f }, { (float)opmenu->GetWidth() * 0.3f, (float)opmenu->GetHeight() * 0.3f }, { 1.0f, 1.0f, 1.0f, 1.0f }, opmenu);
		break;
	}
	default:
		break;
	}
}

void GameLayer::OnUpdate(LiteEngine::Timestep ts)
{
	LiteEngine::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.12f, 1.0f });
	LiteEngine::RenderCommand::Clear();

	LiteEngine::Renderer2D::BeginScene(m_UICamera);
	switch (level)
	{
	case 1:
	case 4:
	{
		menu_head.Draw();
		menu_opt.Draw();
		break;
	}
	case 2:
	case 3:
	{
		float speed = 400.0f;
		m_Player.Velocity = { 0.0f, 0.0f };

		if (LiteEngine::Input::IsKeyPressed(LE_KEY_A)) m_Player.Velocity.x -= speed;
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_D)) m_Player.Velocity.x += speed;
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_W)) m_Player.Velocity.y -= speed;
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_S)) m_Player.Velocity.y += speed;
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT))
		{
			m_Player.Velocity.x *= 2;
			m_Player.Velocity.y *= 2;
		}
		Collision(&m_Player, m_Objects);
		m_Player.Update(ts);

		m_Player.Draw();
		for (auto& obj : m_Objects)
			obj.Draw();
		break;
	}
	default:
		break;
	}
	LiteEngine::Renderer2D::EndScene();
}

void GameLayer::Collision(GameObject* Obj, std::vector<GameObject>& m_Objects)
{

	for (auto& X : m_Objects)
	{
		float x1 = Obj->Size.x / 2.0f + X.Size.x / 2.0f;
		float y1 = Obj->Size.y / 2.0f + X.Size.y / 2.0f;

		float dx = Obj->Position.x - X.Position.x;
		float dy = Obj->Position.y - X.Position.y;

		if (abs(dx) < x1 + 5.0f && abs(dy) < y1 + 5.0f)
		{
			if (x1 - abs(dx) < y1 - abs(dy)) // axis of collision: X
			{
				if (dx * Obj->Velocity.x < 0.0f)
					Obj->Velocity.x = 0;
			}
			else // axis of collision: Y
			{
				if (dy * Obj->Velocity.y < 0.0f)
					Obj->Velocity.y = 0;
			}

		}
	}
}

void GameLayer::OnEvent(LiteEngine::Event& e)
{
	if (e.GetEventType() == LiteEngine::EventType::KeyPressed)
	{
		auto& key = static_cast<LiteEngine::KeyPressedEvent&>(e);

		if (key.GetRepeatCount() == 0)
		{
			if (key.GetKeyCode() == LE_KEY_ESCAPE && level != 4 && level!=1)
			{
				prev_lvl = level;
				level = 4;
				LoadLevel(4);
			}
		}
	}

	if (e.GetEventType() == LiteEngine::EventType::MouseButtonPressed)
	{
		auto& mouse = static_cast<LiteEngine::MouseButtonPressedEvent&>(e);
		if (mouse.GetMouseButton() == LE_MOUSE_BUTTON_LEFT && (level == 4 || level == 1))
		{
			float left = menu_opt.Position.x - menu_opt.Size.x * 0.5f;
			float right = menu_opt.Position.x + menu_opt.Size.x * 0.5f;
			float midX = menu_opt.Position.x;
			float top = menu_opt.Position.y - menu_opt.Size.y * 0.5f;
			float bottom = menu_opt.Position.y + menu_opt.Size.y * 0.5f;

			if (mousepos.x >= left && mousepos.x <= right &&
				mousepos.y >= top && mousepos.y <= bottom)
			{
				if (mousepos.x < midX)
				{
					if (level == 1)
					{
						level = 2;
						LoadLevel(2);
					}
					else
					{
						level = 1;
						LoadLevel(1);
					}
				}
				else
				{
					if (level == 1)
					{
						level = 3;
						LoadLevel(3);
					}
					else
					{
						level = prev_lvl;
						if (level == 1)
							LoadLevel(1);
					}
				}
			}
		}
	}

	if (e.GetEventType() == LiteEngine::EventType::MouseMoved)
	{
		auto& move = static_cast<LiteEngine::MouseMovedEvent&>(e);
		mousepos = { move.GetX(), move.GetY() };
	}
}


// Understand the given two funtions after studying camera guide uploaded in docs

glm::vec2 GameLayer::ScreenToWorld(float mx, float my) const
{
	if (m_WindowWidth == 0.0f || m_WindowHeight == 0.0f)
		return { 0.0f, 0.0f };

	float ndcX = (2.0f * mx) / m_WindowWidth - 1.0f;
	float ndcY = 1.0f - (2.0f * my) / m_WindowHeight;

	glm::mat4 invVP = glm::inverse(m_CameraController.GetCamera().GetViewProjectionMatrix());
	glm::vec4 world = invVP * glm::vec4(ndcX, ndcY, 0.0f, 1.0f);
	return { world.x, world.y };
}

glm::vec2 GameLayer::ScreenToUI(float mx, float my) const
{
	if (m_WindowWidth == 0.0f || m_WindowHeight == 0.0f)
		return { 0.0f, 0.0f };

	return { mx * (1280.0f / m_WindowWidth), my * (720.0f / m_WindowHeight) };
}