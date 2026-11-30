#include "hzpch.h"
#include "game.h"

Game::Game()
	: Layer("Game"),
	m_Camera(0.0f, 1280.0f, 720.0f, 0.0f),
	m_Position(1240.0f, 680.0f),
	m_Size(80.0f, 80.0f),
	m_Color(0.0f, 0.0f, 1.0f, 0.5f),

	n_Position(620.0f, 280.0f),
	n_Size(80.0f, 80.0f),
	n_Color(1.0f, 1.0f, 1.0f, 1.0f),
	n2_Position(260.0f, 340.0f),
	n2_Size(80.0f, 80.0f),
	n2_Color(1.0f, 1.0f, 1.0f, 1.0f),
	n1_Position(260.0f, 340.0f),
	n1_Size(80.0f, 80.0f),
	n1_Color(0.0f, 1.0f, 1.0f, 1.0f),
	m_Speed(400.0f),
	rspace(false),
	bspace(false),
	gspace(false),
	toggle0(0), toggleT(0), toggleY(0), toggleA(0), toggleD(0),toggleW(0),toggleS(0),
	L(0), U(0),Auto(0),fcount(0)
{
}

void Game::OnUpdate(LiteEngine::Timestep ts)
{
	float dt = std::min((float)ts, 0.05f);

	// Auto mode toggle
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_0))
	{
		if (toggle0 == 0)
		{
			toggle0 = 1;
			Auto = 1 - Auto;
		}
	}
	else
		toggle0 = 0;

	// Size Increase along with restrictions
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_T))
	{
		

		if (toggleT == 0)
		{
			toggleT = 1;

			glm::vec2 newSize = m_Size + glm::vec2(5.0f, 5.0f);
			glm::vec2 newPos = m_Position;

			float reqX = (n_Size.x + newSize.x) / 2.0f;
			float reqY = (n_Size.y + newSize.y) / 2.0f;
			float dx = newPos.x - n_Position.x;
			float dy = newPos.y - n_Position.y;
			if (abs(dx) < reqX && abs(dy) < reqY)
			{
				if (reqX - abs(dx) < reqY - abs(dy))
					newPos.x = n_Position.x + (dx >= 0.0f ? reqX : -reqX);
				else
					newPos.y = n_Position.y + (dy >= 0.0f ? reqY : -reqY);
			}

			float req1X = (n1_Size.x + newSize.x) / 2.0f;
			float req1Y = (n1_Size.y + newSize.y) / 2.0f;
			float dx1 = newPos.x - n1_Position.x;
			float dy1 = newPos.y - n1_Position.y;
			if (abs(dx1) < req1X && abs(dy1) < req1Y)
			{
				if (req1X - abs(dx1) < req1Y - abs(dy1))
					newPos.x = n1_Position.x + (dx1 >= 0.0f ? req1X : -req1X);
				else
					newPos.y = n1_Position.y + (dy1 >= 0.0f ? req1Y : -req1Y);
			}

			if (newPos.x > 1280.0f - newSize.x / 2.0f) newPos.x = 1280.0f - newSize.x / 2.0f;
			if (newPos.x < newSize.x / 2.0f)           newPos.x = newSize.x / 2.0f;
			if (newPos.y > 720.0f - newSize.y / 2.0f)  newPos.y = 720.0f - newSize.y / 2.0f;
			if (newPos.y < newSize.y / 2.0f)           newPos.y = newSize.y / 2.0f;

			bool hitN = abs(newPos.x - n_Position.x) < reqX - 0.01f &&
				abs(newPos.y - n_Position.y) < reqY - 0.01f;
			bool hitN1 = abs(newPos.x - n1_Position.x) < req1X - 0.01f &&
				abs(newPos.y - n1_Position.y) < req1Y - 0.01f;

			if (!hitN && !hitN1 && newSize.x <= 1280.0f && newSize.y <= 720.0f)
			{
				m_Position = newPos;
				m_Size = newSize;
			}
		}
	}
	else
		toggleT = 0;

	// Size Decrease
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_Y))
	{
		if (m_Size.x <= 6.0f)
			toggleY = 1;
		if (toggleY == 0)
		{
			toggleY = 1;
			m_Size.x -= 5.0f;
			m_Size.y -= 5.0f;
		}
	}
	else
		toggleY = 0;

	// Color Change varying individual brightness
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_SPACE))
	{
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_R))
		{
			if (rspace == false)
			{
				rspace = true;
				if (m_Color.r >= 0.99f)
					m_Color.r = 0.0f;
				else
					m_Color.r += 0.2f;
			}
		}
		else
			rspace = false;

		if (LiteEngine::Input::IsKeyPressed(LE_KEY_G))
		{
			if (gspace == false)
			{
				gspace = true;
				if (m_Color.g >= 0.99f)
					m_Color.g = 0.0f;
				else
					m_Color.g += 0.2f;
			}
		}
		else
			gspace = false;

		if (LiteEngine::Input::IsKeyPressed(LE_KEY_B))
		{
			if (bspace == false)
			{
				bspace = true;
				if (m_Color.b >= 0.99f)
					m_Color.b = 0.0f;
				else
					m_Color.b += 0.2f;
			}
		}
		else
			bspace = false;
	}

	// Movement along with collision handling
	if (Auto == 0)
	{
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_A) || LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT))
		{
			if (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT))
				m_Position.x -= m_Speed * dt * 2;
			else
				m_Position.x -= m_Speed * dt;

			if (m_Position.x - n_Position.x >= 0.0 && (m_Position.x - n_Position.x < (n_Size.x) / 2 + (m_Size.x) / 2) && abs(n_Position.y - m_Position.y) < ((n_Size.y) / 2 + (m_Size.y) / 2))
				m_Position.x = n_Position.x + (n_Size.x) / 2 + (m_Size.x) / 2;
			if (m_Position.x - n1_Position.x >= 0.0 && (m_Position.x - n1_Position.x < (n1_Size.x) / 2 + (m_Size.x) / 2) && abs(n1_Position.y - m_Position.y) < ((n1_Size.y) / 2 + (m_Size.y) / 2))
				m_Position.x = n1_Position.x + (n1_Size.x) / 2 + (m_Size.x) / 2;
		}
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_D) || LiteEngine::Input::IsKeyPressed(LE_KEY_RIGHT))
		{
			if (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT))
				m_Position.x += m_Speed * dt * 2;
			else
				m_Position.x += m_Speed * dt;

			if (n_Position.x - m_Position.x >= 0.0 && (n_Position.x - m_Position.x < (n_Size.x) / 2 + (m_Size.x) / 2) && abs(n_Position.y - m_Position.y) < ((n_Size.y) / 2 + (m_Size.y) / 2))
				m_Position.x = n_Position.x - ((n_Size.x) / 2 + (m_Size.x) / 2);
			if (n1_Position.x - m_Position.x >= 0.0 && (n1_Position.x - m_Position.x < (n1_Size.x) / 2 + (m_Size.x) / 2) && abs(n1_Position.y - m_Position.y) < ((n1_Size.y) / 2 + (m_Size.y) / 2))
				m_Position.x = n1_Position.x - ((n1_Size.x) / 2 + (m_Size.x) / 2);
		}
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_W) || LiteEngine::Input::IsKeyPressed(LE_KEY_UP))
		{
			if (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT))
				m_Position.y -= m_Speed * dt * 2;
			else
				m_Position.y -= m_Speed * dt;

			if (m_Position.y - n1_Position.y >= 0.0 && (m_Position.y - n1_Position.y < (n1_Size.y) / 2 + (m_Size.y) / 2) && abs(n1_Position.x - m_Position.x) < ((n1_Size.x) / 2 + (m_Size.x) / 2))
				m_Position.y = n1_Position.y + (n1_Size.y) / 2 + (m_Size.y) / 2;
			if (m_Position.y - n_Position.y >= 0.0 && (m_Position.y - n_Position.y < (n_Size.y) / 2 + (m_Size.y) / 2) && abs(n_Position.x - m_Position.x) < ((n_Size.x) / 2 + (m_Size.x) / 2))
				m_Position.y = n_Position.y + (n_Size.y) / 2 + (m_Size.y) / 2;
		}
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_S) || LiteEngine::Input::IsKeyPressed(LE_KEY_DOWN))
		{
			if (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT))
				m_Position.y += m_Speed * dt * 2;
			else
				m_Position.y += m_Speed * dt;

			if (n_Position.y - m_Position.y >= 0.0 && (n_Position.y - m_Position.y < (n_Size.y) / 2 + (m_Size.y) / 2) && abs(n_Position.x - m_Position.x) < ((n_Size.x) / 2 + (m_Size.x) / 2))
				m_Position.y = n_Position.y - ((n_Size.y) / 2 + (m_Size.y) / 2);
			if (n1_Position.y - m_Position.y >= 0.0 && (n1_Position.y - m_Position.y < (n1_Size.y) / 2 + (m_Size.y) / 2) && abs(n1_Position.x - m_Position.x) < ((n1_Size.x) / 2 + (m_Size.x) / 2))
				m_Position.y = n1_Position.y - ((n1_Size.y) / 2 + (m_Size.y) / 2);
		}
	}
	else
	{
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_A) || LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT))
		{
			if (toggleA == 0)
			{
				toggleA = 1;
				if (L == 0)
					L = 1;
				else if (L == -1)
					L = 0;
			}
		}
		else
			toggleA = 0;

		if (LiteEngine::Input::IsKeyPressed(LE_KEY_D) || LiteEngine::Input::IsKeyPressed(LE_KEY_RIGHT))
		{
			if (toggleD == 0)
			{
				toggleD = 1;
				if (L == 0)
					L = -1;
				else if (L == 1)
					L = 0;
			}
		}
		else
			toggleD = 0;

		

		if (LiteEngine::Input::IsKeyPressed(LE_KEY_W) || LiteEngine::Input::IsKeyPressed(LE_KEY_UP))
		{
			if (toggleW == 0)
			{
				toggleW = 1;
				if (U == 0)
					U = 1;
				else if (U == -1)
					U = 0;
			}
		}
		else
			toggleW = 0;

		if (LiteEngine::Input::IsKeyPressed(LE_KEY_S) || LiteEngine::Input::IsKeyPressed(LE_KEY_DOWN))
		{
			if (toggleS == 0)
			{
				toggleS = 1;
				if (U == 0)
					U = -1;
				else if (U == 1)
					U = 0;
			}
		}
		else
			toggleS = 0;


		if (L == 1)
		{
			if(LiteEngine::Input::IsKeyPressed(LE_KEY_D) || LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT))
				m_Position.x -= m_Speed * dt*2;
			else
				m_Position.x -= m_Speed * dt;
			

			if (m_Position.x - n_Position.x >= 0.0 && (m_Position.x - n_Position.x < (n_Size.x) / 2 + (m_Size.x) / 2) && abs(n_Position.y - m_Position.y) < ((n_Size.y) / 2 + (m_Size.y) / 2))
			{
				m_Position.x = n_Position.x + (n_Size.x) / 2 + (m_Size.x) / 2;
				L = 0;
			}
			if (m_Position.x - n1_Position.x >= 0.0 && (m_Position.x - n1_Position.x < (n1_Size.x) / 2 + (m_Size.x) / 2) && abs(n1_Position.y - m_Position.y) < ((n1_Size.y) / 2 + (m_Size.y) / 2))
			{
				m_Position.x = n1_Position.x + (n1_Size.x) / 2 + (m_Size.x) / 2;
				L = 0;
			}
			if (m_Position.x < (m_Size.x) / 2.0f)
			{
				m_Position.x = (m_Size.x) / 2.0f;
				L = 0;
			}
		}
		else if (L == -1)
		{
			if (LiteEngine::Input::IsKeyPressed(LE_KEY_D) || LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT))
				m_Position.x += m_Speed * dt * 2;
			else
				m_Position.x += m_Speed * dt;

			if (n_Position.x - m_Position.x >= 0.0 && (n_Position.x - m_Position.x < (n_Size.x) / 2 + (m_Size.x) / 2) && abs(n_Position.y - m_Position.y) < ((n_Size.y) / 2 + (m_Size.y) / 2))
			{
				m_Position.x = n_Position.x - ((n_Size.x) / 2 + (m_Size.x) / 2);
				L = 0;
			}
			if (n1_Position.x - m_Position.x >= 0.0 && (n1_Position.x - m_Position.x < (n1_Size.x) / 2 + (m_Size.x) / 2) && abs(n1_Position.y - m_Position.y) < ((n1_Size.y) / 2 + (m_Size.y) / 2))
			{
				m_Position.x = n1_Position.x - ((n1_Size.x) / 2 + (m_Size.x) / 2);
				L = 0;
			}
			if (m_Position.x > 1280.0f - (m_Size.x) / 2.0f)
			{
				m_Position.x = 1280.0f - (m_Size.x) / 2.0f;
				L = 0;
			}
		}

		if (U == 1)
		{
			if (LiteEngine::Input::IsKeyPressed(LE_KEY_D) || LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT))
				m_Position.y -= m_Speed * dt * 2;
			else
				m_Position.y -= m_Speed * dt;

			if (m_Position.y - n1_Position.y >= 0.0 && (m_Position.y - n1_Position.y < (n1_Size.y) / 2 + (m_Size.y) / 2) && abs(n1_Position.x - m_Position.x) < ((n1_Size.x) / 2 + (m_Size.x) / 2))
			{
				m_Position.y = n1_Position.y + (n1_Size.y) / 2 + (m_Size.y) / 2;
				U = 0;
			}
			if (m_Position.y - n_Position.y >= 0.0 && (m_Position.y - n_Position.y < (n_Size.y) / 2 + (m_Size.y) / 2) && abs(n_Position.x - m_Position.x) < ((n_Size.x) / 2 + (m_Size.x) / 2))
			{
				m_Position.y = n_Position.y + (n_Size.y) / 2 + (m_Size.y) / 2;
				U = 0;
			}
			if (m_Position.y < (m_Size.y) / 2.0f)
			{
				m_Position.y = (m_Size.y) / 2.0f;
				U = 0;
			}
		}
		else if (U == -1)
		{
			if (LiteEngine::Input::IsKeyPressed(LE_KEY_D) || LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT))
				m_Position.y += m_Speed * dt * 2;
			else
				m_Position.y += m_Speed * dt;

			if (n_Position.y - m_Position.y >= 0.0 && (n_Position.y - m_Position.y < (n_Size.y) / 2 + (m_Size.y) / 2) && abs(n_Position.x - m_Position.x) < ((n_Size.x) / 2 + (m_Size.x) / 2))
			{
				m_Position.y = n_Position.y - ((n_Size.y) / 2 + (m_Size.y) / 2);
				U = 0;
			}
			if (n1_Position.y - m_Position.y >= 0.0 && (n1_Position.y - m_Position.y < (n1_Size.y) / 2 + (m_Size.y) / 2) && abs(n1_Position.x - m_Position.x) < ((n1_Size.x) / 2 + (m_Size.x) / 2))
			{
				m_Position.y = n1_Position.y - ((n1_Size.y) / 2 + (m_Size.y) / 2);
				U = 0;
			}
			if (m_Position.y > 720.0f - (m_Size.y) / 2.0f)
			{
				m_Position.y = 720.0f - (m_Size.y) / 2.0f;
				U = 0;
			}
		}

		
	}

	// Screen restricted movement
	if (m_Position.x > 1280.0f - (m_Size.x) / 2.0f)
		m_Position.x = 1280.0f - (m_Size.x) / 2.0f;
	if (m_Position.x < (m_Size.x) / 2.0f)
		m_Position.x = (m_Size.x) / 2.0f;
	if (m_Position.y > 720.0f - (m_Size.y) / 2.0f)
		m_Position.y = 720.0f - (m_Size.y) / 2.0f;
	if (m_Position.y < (m_Size.y) / 2.0f)
		m_Position.y = (m_Size.y) / 2.0f;

	LiteEngine::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.12f, 1.0f });
	LiteEngine::RenderCommand::Clear();

	//m_Camera.SetProjection(m_Position.x-640.0f, m_Position.x + 640.0f, m_Position.y + 360.0f, m_Position.y - 360.0f);

	n2_Size = m_Size;
	n2_Color = { 1.0f,1.0f, 1.0f, m_Color.a * 0.6f };
	
	LiteEngine::Renderer2D::BeginScene(m_Camera);

	LiteEngine::Renderer2D::BeginScene(m_Camera);
	if ((LiteEngine::Input::IsKeyPressed(LE_KEY_D) ||(L==-1)) && (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT)))
	{
		n2_Size.x = m_Size.x * 0.5f;
		n2_Position.x = m_Position.x - m_Size.x / 2 - n2_Size.x / 2;
		n2_Position.y = m_Position.y;

		LiteEngine::Renderer2D::DrawQuad(n2_Position, n2_Size, n2_Color);
	}
	if ((LiteEngine::Input::IsKeyPressed(LE_KEY_A) || (L==1)) && (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT)))
	{
		n2_Size.x = m_Size.x * 0.5f;
		n2_Position.x = m_Position.x + m_Size.x / 2 + n2_Size.x / 2;
		n2_Position.y = m_Position.y;
		LiteEngine::Renderer2D::DrawQuad(n2_Position, n2_Size, n2_Color);
	}
	if ((LiteEngine::Input::IsKeyPressed(LE_KEY_W) || (U==1)) && (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT)))
	{
		n2_Size.y = m_Size.y * 0.5f;
		n2_Size.x = m_Size.x;
		n2_Position.y = m_Position.y + m_Size.y / 2 + n2_Size.y / 2;
		n2_Position.x = m_Position.x;
		LiteEngine::Renderer2D::DrawQuad(n2_Position, n2_Size, n2_Color);
	}
	if ((LiteEngine::Input::IsKeyPressed(LE_KEY_S) || (U==-1))&& (LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT)))
	{
		n2_Size.y = m_Size.y * 0.5f;
		n2_Size.x = m_Size.x;
		n2_Position.y = m_Position.y - m_Size.y / 2 - n2_Size.y / 2;
		n2_Position.x = m_Position.x;
		LiteEngine::Renderer2D::DrawQuad(n2_Position, n2_Size, n2_Color);
	}
	LiteEngine::Renderer2D::DrawQuad(n1_Position, n1_Size, n1_Color);
	LiteEngine::Renderer2D::DrawQuad(n_Position, n_Size, n_Color);
	LiteEngine::Renderer2D::DrawQuad(m_Position, m_Size, m_Color);
	LiteEngine::Renderer2D::EndScene();
}

/*
	Tasks :
	1) add movement using arrow keys
	2) shift key to double movement speed
	3) space bar to  change color
	4) dont let the sqaure escpe the screen
*/