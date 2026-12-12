
#include "SniperProj.h"
#include "Level.h"

Texture* SniperProj::s_pTexture = nullptr;

SniperProj::SniperProj()
{
	SetDirection(-Vector2::UNIT_Y);
	SetCollisionRadius(9);
}

void SniperProj::Update(const GameTime& gameTime)
{
	if (IsActive())
	{
		Vector2 translation = m_direction * m_speed * gameTime.GetElapsedTime();
		TranslatePosition(translation);

		Vector2 position = GetPosition();
		Vector2 size = s_pTexture->GetSize();

		// Is the projectile off the screen?
		if (position.Y < -size.Y) Deactivate();
		else if (position.X < -size.X) Deactivate();
		else if (position.Y > Game::GetScreenHeight() + size.Y) Deactivate();
		else if (position.X > Game::GetScreenWidth() + size.X) Deactivate();
	}

	GameObject::Update(gameTime);
}

void SniperProj::Draw(SpriteBatch& spriteBatch)
{
	if (IsActive())
	{
		const float alpha = GetCurrentLevel()->GetAlpha();
		spriteBatch.Draw(s_pTexture, GetPosition(), Color::RED * alpha, s_pTexture->GetCenter());
	}
}

void SniperProj::Activate(const Vector2& position, bool wasShotByPlayer)
{
	m_wasShotByPlayer = wasShotByPlayer;
	SetPosition(position);

	GameObject::Activate();
}

std::string SniperProj::ToString() const
{
	return std::string((WasShotByPlayer()) ? "Player" : "Enemy").append(" SniperProj");
}

CollisionType SniperProj::GetCollisionType() const
{
	CollisionType shipType = WasShotByPlayer() ? CollisionType::Player : CollisionType::Enemy;
	return (shipType | GetProjectileType());
}