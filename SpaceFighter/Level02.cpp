

#include "Level02.h"
#include "BioEnemyShip.h"


void Level02::LoadContent(ResourceManager& resourceManager)
{
	// Setup enemy ships
	Texture* pTexture = resourceManager.Load<Texture>("Textures\\BioEnemyShip.png");
	Texture* pHeavyTexture = resourceManager.Load<Texture>("Textures\\BioEnemyShipHeavy.png");

	AudioSample* pShootSound = resourceManager.Load<AudioSample>("Audio\\Effects\\EnemyGun.wav");
	pShootSound->SetVolume(0.3f);

	AudioSample* pHeavySound = resourceManager.Load<AudioSample>("Audio\\Effects\\HeavyGun.wav");
	pHeavySound->SetVolume(0.5f);

	const int COUNT = 22;

	double xPositions[COUNT] =
	{
		0.25, 0.2, 0.3,
		0.75, 0.8, 0.7,
		0.3, 0.25, 0.35, 0.2, 0.4,
		0.7, 0.75, 0.65, 0.8, 0.6,
		0.5, 0.4, 0.6, 0.45, 0.55, .6
	};

	double delays[COUNT] =
	{
		0.0, 0.25, 0.25,
		3.0, 0.25, 0.25,
		3.25, 0.25, 0.25, 0.25, 0.25,
		3.25, 0.25, 0.25, 0.25, 0.25,
		3.5, 0.3, 0.3, 0.3, 0.3, 0.3
	};

	float delay = 3.0; // start delay
	Vector2 position;

	for (int i = 0; i < COUNT; i++)
	{
		delay += delays[i];
		position.Set(xPositions[i] * Game::GetScreenWidth(), -pTexture->GetCenter().Y);

		BioEnemyShip* pEnemy = new BioEnemyShip();
		pEnemy->SetTexture(pTexture);
		pEnemy->SetShootSound(pShootSound);
		pEnemy->SetCurrentLevel(this);
		pEnemy->Initialize(position, (float)delay);
		AddGameObject(pEnemy);
	}

	position.Set(Game::GetScreenWidth() * 0.5f, -pHeavyTexture->GetCenter().Y);
	HeavyEnemyShip* pHeavyEnemy = new HeavyEnemyShip();
	pHeavyEnemy->SetTexture(pHeavyTexture);
	pHeavyEnemy->SetShootSound(pHeavySound);
	pHeavyEnemy->SetCurrentLevel(this);
	pHeavyEnemy->Initialize(position, 8.0);
	AddGameObject(pHeavyEnemy);

	// Setup the scrolling city background
	SetBackground(resourceManager.Load<Texture>("Textures\\Level02City.png"));
	SetBackgroundScrollSpeed(45);

	Level::LoadContent(resourceManager);
}

