
#include "EnemyShip.h"
#include "Blaster.h"
#include "Level.h"


EnemyShip::EnemyShip()
{
	SetMaxHitPoints(1);
	SetCollisionRadius(20);

	Blaster* pBlaster = new Blaster("Enemy Blaster", false);
	pBlaster->SetCooldownSeconds(1);
	AttachItem(pBlaster, Vector2(0, 20));
}


void EnemyShip::Update(const GameTime& gameTime)
{
	if (m_delaySeconds > 0)
	{
		m_delaySeconds -= gameTime.GetElapsedTime();

		if (m_delaySeconds <= 0)
		{
			GameObject::Activate();
		}
	}

	if (IsActive())
	{
		m_activationSeconds += gameTime.GetElapsedTime();
		if (m_activationSeconds > 2 && !IsOnScreen()) Deactivate();

		m_shootTimer -= gameTime.GetElapsedTime();
		if (m_shootTimer <= 0 && IsOnScreen())
		{
			Fire();
			m_shootTimer = Math::GetRandomInt(2, 4);
		}
	}

	Ship::Update(gameTime);
}


void EnemyShip::Initialize(const Vector2 position, const double delaySeconds)
{
	SetPosition(position);
	m_delaySeconds = delaySeconds;
	m_shootTimer = Math::GetRandomInt(1, 3);
	GetWeapon("Enemy Blaster")->SetProjectilePool(GetCurrentLevel()->GetProjectiles());

	Ship::Initialize();
}


void EnemyShip::Hit(const float damage)
{
	Ship::Hit(damage);
}

void EnemyShip::Fire()
{
	FireWeapons();
}
