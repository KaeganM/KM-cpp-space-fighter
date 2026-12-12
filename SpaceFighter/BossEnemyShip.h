#pragma once

#include "EnemyShip.h"

/** @brief Represents an enemy ship that is biological in nature. */
class BossEnemyShip : public EnemyShip
{

public:

	/** @brief Creates a new instance of BossEnemyShip. */
	BossEnemyShip();
	virtual ~BossEnemyShip() {}

	/** @brief Sets the texture that will be used to render the enemy ship.
		@param pTexture A pointer to the texture. */
	virtual void SetTexture(Texture* pTexture2) { m_pTexture2 =	pTexture2; }

	/** @brief Updates the enemy ship.
		@param gameTime A reference to the game time object. */
	virtual void Update(const GameTime& gameTime);

	/** @brief Draws the enemy ship.
		@param spriteBatch A reference to the game's sprite batch, used for rendering. */
	virtual void Draw(SpriteBatch& spriteBatch);


private:

	Texture* m_pTexture2 = nullptr;
	float m_horizontalDirection = 1.0f;

};
