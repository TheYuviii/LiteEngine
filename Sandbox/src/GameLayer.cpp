#include "hzpch.h"
#include "GameLayer.h"

GameLayer::GameLayer()
	: Layer("GameLayer"), m_Camera(0.0f, 1280.0f, 720.0f, 0.0f)
{
}

void GameLayer::OnAttach()
{
	m_Objects.clear();

	// use any texture you want
	LiteEngine::Ref<LiteEngine::Texture2D> Ball = LiteEngine::Texture2D::Create("assets/textures/ball.png");
	LiteEngine::Ref<LiteEngine::Texture2D> block = LiteEngine::Texture2D::Create("assets/textures/block.png");
	// inspect what Ref here is (also study about smart pointers in C++) 

	// also see why we need to pass just this small file path and not preface it as "SandBox/assets/textures/ball.png", for this
	// you can right click on Sandbox on the solution explorer -> properties -> debugging -> see the working directly already set to sandbox

	m_Player = GameObject({ 100.0f, 360.0f }, { 70.0f, 70.0f }, { 0.2f, 0.8f, 1.0f, 1.0f }, 0,block);
	m_Objects.push_back(GameObject({ 400.0f, 200.0f }, { 80.0f, 80.0f }, { 0.3f, 0.9f, 0.4f, 1.0f }, 1));
	m_Objects.push_back(GameObject({ 600.0f, 400.0f }, { 80.0f, 80.0f }, { 1.0f, 0.9f, 0.4f, 1.0f }, 0));
	m_Objects.push_back(GameObject({ 1280.0f, 360.0f }, { 0.0f, 720.0f }, { 1.0f, 0.9f, 0.4f, 1.0f }, 0));
	m_Objects.push_back(GameObject({ 0.0f, 360.0f }, { 0.0f, 720.0f }, { 1.0f, 0.9f, 0.4f, 1.0f }, 0));
	m_Objects.push_back(GameObject({ 640.0f, 0.0f }, { 1280.0f, 0.0f }, { 1.0f, 0.9f, 0.4f, 1.0f }, 0));
	m_Objects.push_back(GameObject({ 640.0f, 720.0f }, { 1280.0f, 0.0f }, { 1.0f, 0.9f, 0.4f, 1.0f }, 0));
	ball = GameObject({ 200.0f, 360.0f }, { 70.0f, 70.0f }, { 0.2f, 0.8f, 1.0f, 1.0f }, 1, Ball);

	Pause = false;
	Drag = false;

}

void GameLayer::OnUpdate(LiteEngine::Timestep ts)
{
	float dt = std::min((float)ts, 0.05f);




	if (!Pause)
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

		std::vector<GameObject> x = { m_Player };
		Collision(&ball, x);
		x = { ball };

		Collision(&ball, m_Objects);
		if (!Pause)
		{
			m_Player.Update(dt);
			ball.Update(dt);

			for (auto& obj : m_Objects)
			{
				obj.Update(dt);
			}
			//m_Player.Position.x = std::clamp(m_Player.Position.x, m_Player.Size.x / 2, 1280.0f - m_Player.Size.x / 2);
			//m_Player.Position.y = std::clamp(m_Player.Position.y, m_Player.Size.y / 2, 720.0f - m_Player.Size.y / 2);
			//ball.Position.x = std::clamp(ball.Position.x, ball.Size.x / 2, 1280.0f - ball.Size.x / 2);
			//ball.Position.y = std::clamp(ball.Position.y, ball.Size.y / 2, 720.0f - ball.Size.y / 2);
		}


	}
	LiteEngine::Renderer2D::BeginScene(m_Camera);


	LiteEngine::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.12f, 1.0f });
	LiteEngine::RenderCommand::Clear();

	m_Player.Draw();
	ball.Draw();
	for (auto& obj : m_Objects)
		obj.Draw();

	LiteEngine::Renderer2D::EndScene();
}

void GameLayer::OnEvent(LiteEngine::Event& e)
{
	if (e.GetEventType() == LiteEngine::EventType::KeyPressed)
	{
		auto& key = static_cast<LiteEngine::KeyPressedEvent&>(e);

		if (key.GetRepeatCount() == 0)
		{
			if (key.GetKeyCode() == LE_KEY_P)
			{
				Pause = !Pause;
			}
			else if (key.GetKeyCode() == LE_KEY_R)
			{
				GameLayer::OnAttach();
			}
		}
	}

	if (e.GetEventType() == LiteEngine::EventType::MouseButtonPressed && (!Pause) && (!(ball.Velocity.x) > 0.2f))
	{
		auto& mouse = static_cast<LiteEngine::MouseButtonPressedEvent&>(e);
		if (mouse.GetMouseButton() == LE_MOUSE_BUTTON_LEFT)
		{
			Drag = true;
			Start = mousepos;

			if (abs(Start.x - ball.Position.x) > ball.Size.x)
			Drag = false;

		}
	}

	if (e.GetEventType() == LiteEngine::EventType::MouseMoved && (!Pause) && (!(ball.Velocity.x) > 0.2f))
	{
		auto& move = static_cast<LiteEngine::MouseMovedEvent&>(e);
		mousepos = { move.GetX(), move.GetY() };
	}

	if (e.GetEventType() == LiteEngine::EventType::MouseButtonReleased && (!Pause) && (!(ball.Velocity.x) > 0.2f))
	{
		auto& button = static_cast<LiteEngine::MouseButtonReleasedEvent&>(e);
		if (button.GetMouseButton() == LE_MOUSE_BUTTON_LEFT && Drag)
		{
			if (Drag)
			ball.Velocity = (Start - mousepos) * 4.0f;

			Drag = false;

		}
	}
}

void GameLayer::Collision(GameObject* Obj, std::vector<GameObject>& m_Objects)
{
	if (Obj->Auto == 0)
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
	else
		for (auto& X : m_Objects)
		{
			float x1 = Obj->Size.x / 2.0f + X.Size.x / 2.0f;
			float y1 = Obj->Size.y / 2.0f + X.Size.y / 2.0f;

			float dx = Obj->Position.x - X.Position.x;
			float dy = Obj->Position.y - X.Position.y;

			if (abs(dx) < x1 - 0.2f && abs(dy) < y1 - 0.2f)
			{
				if (x1 - abs(dx) < y1 - abs(dy)) // axis of collision: X
				{
					if (dx * Obj->Velocity.x < 0.0f)
						Obj->Velocity.x *= -0.8f;
				}
				else // axis of collision: Y
				{
					if (dy * Obj->Velocity.y < 0.0f)
						Obj->Velocity.y *= -0.8f;
				}

				if (abs(X.Velocity.x) > 0.1f && X.Velocity.x * (Obj->Position.x - X.Position.x) > 0.0f)
					Obj->Velocity.x = X.Velocity.x;
				if (abs(X.Velocity.y) > 0.1f && X.Velocity.y * (Obj->Position.x - X.Position.x) < 0.0f)
					Obj->Velocity.y = X.Velocity.y;

			}


		}

}
