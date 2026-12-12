
#include "BossEnemyShip.h"
#include "Level.h"
#include <algorithm>


BossEnemyShip::BossEnemyShip()
{
	SetSpeed(150);
	SetMaxHitPoints(25);
	SetCollisionRadius(40);
}


void BossEnemyShip::Update(const GameTime& gameTime)
{
	if (IsActive())
	{
		float x = sin(gameTime.GetTotalTime() * Math::PI + GetIndex());
		x *= GetSpeed() * gameTime.GetElapsedTime() * 10.2f;
		TranslatePosition(GetSpeed() * gameTime.GetElapsedTime() * m_horizontalDirection, x);

		const float halfWidth = (float)m_pTexture2->GetWidth();
		const float halfHeight = (float)m_pTexture2->GetHeight();
		Vector2 position = GetPosition();
		const float leftEdge = halfWidth;
		const float rightEdge = (float)Game::GetScreenWidth() - halfWidth;
		const float unclampedX = position.X;
		position.X = std::max(leftEdge, std::min(position.X, rightEdge));
		position.Y = std::max(halfHeight, std::min(position.Y, (float)Game::GetScreenHeight() - halfHeight));

		if (position.X != unclampedX)
		{
			m_horizontalDirection *= -1.0f;
		}

		SetPosition(position);
	}

	EnemyShip::Update(gameTime);
}


void BossEnemyShip::Draw(SpriteBatch& spriteBatch)
{
	if (IsActive())
	{
		const float alpha = GetCurrentLevel()->GetAlpha();
		spriteBatch.Draw(m_pTexture2, GetPosition(), Color::RED * alpha, m_pTexture2->GetCenter(), Vector2(2.0f, 2.0f), Math::PI, 1);
	}
}
