
#include "MainMenuScreen.h"
#include "GameplayScreen.h"

class LevelSelectScreen : public MenuScreen
{
public:
	LevelSelectScreen()
	{
		SetTransitionInTime(0.5f);
		SetTransitionOutTime(0.5f);
		Show();
	}

	virtual void LoadContent(ResourceManager& resourceManager)
	{
		m_pBackground = resourceManager.Load<Texture>("Textures\\MenuClouds.png");

		Font::SetLoadSize(40, true);
		Font* pFont = resourceManager.Load<Font>("Fonts\\ColdCLassic.ttf");

		SetDisplayCount(3);

		MenuItem* level1 = new MenuItem("Level 1");
		level1->SetPosition(Vector2(100, 250));
		level1->SetFont(pFont);
		level1->SetColor(Color::BURLYWOOD);
		level1->SetSelected(true);
		AddMenuItem(level1);

		MenuItem* level2 = new MenuItem("Level 2");
		level2->SetPosition(Vector2(100, 300));
		level2->SetFont(pFont);
		level2->SetColor(Color::BURLYWOOD);
		AddMenuItem(level2);

		MenuItem* back = new MenuItem("Back");
		back->SetPosition(Vector2(100, 350));
		back->SetFont(pFont);
		back->SetColor(Color::BURLYWOOD);
		AddMenuItem(back);

		level1->SetOnSelect([this]() { StartLevel1(); });
		level2->SetOnSelect([this]() { StartLevel2(); });
		back->SetOnSelect([this]() { GoBack(); });
	}

	virtual void Update(const GameTime& gameTime)
	{
		const float alpha = GetAlpha();
		const float offset = sinf(gameTime.GetTotalTime() * 10) * 5 + 5;

		for (MenuItem* pItem : GetMenuItems())
		{
			const bool isSelected = pItem->IsSelected();
			pItem->SetAlpha(alpha);
			pItem->SetColor(isSelected ? Color::WHITE : Color::ORANGERED);
			pItem->SetTextOffset(isSelected ? Vector2::UNIT_X * offset : Vector2::ZERO);
		}

		MenuScreen::Update(gameTime);
	}

	virtual void Draw(SpriteBatch& spriteBatch)
	{
		spriteBatch.Begin();
		spriteBatch.Draw(m_pBackground, Vector2::ZERO, Color::WHITE * GetAlpha(), Vector2::ZERO,
			Vector2((float)Game::GetScreenWidth() / m_pBackground->GetWidth(),
				(float)Game::GetScreenHeight() / m_pBackground->GetHeight()));
		spriteBatch.Draw(m_pBackground, Vector2(80, 235),
			Color(0, 0, 0, 0.45f * GetAlpha()), Vector2::ZERO, Vector2(0.25f, 0.21f));
		MenuScreen::Draw(spriteBatch);
		spriteBatch.End();
	}

private:
	Texture* m_pBackground = nullptr;

	void StartLevel1()
	{
		SetOnRemove([this]() { AddScreen(new GameplayScreen(0)); });
		Exit();
	}

	void StartLevel2()
	{
		SetOnRemove([this]() { AddScreen(new GameplayScreen(1)); });
		Exit();
	}

	void GoBack()
	{
		SetOnRemove([this]() { AddScreen(new MainMenuScreen()); });
		Exit();
	}
};


MainMenuScreen::MainMenuScreen()
{
	// when the screen is removed, quit the game
	SetOnRemove([this](){ GetGame()->Quit(); });

	SetTransitionInTime(1);
	SetTransitionOutTime(0.5f);

	Show();
}

void MainMenuScreen::LoadContent(ResourceManager& resourceManager)
{
	m_pBackground = resourceManager.Load<Texture>("Textures\\MenuClouds.png");

	// Logo
	m_pTexture = resourceManager.Load<Texture>("Textures\\LogoCommand.png");
	m_texturePosition = Game::GetScreenCenter() - Vector2::UNIT_Y * 150;
	m_pPlayerPlane = resourceManager.Load<Texture>("Textures\\PlayerShip.png");

	// Create the menu items
	const int COUNT = 2;
	MenuItem *pItem;
	Font::SetLoadSize(40, true);
	Font *pFont = resourceManager.Load<Font>("Fonts\\ColdCLassic.ttf");

	SetDisplayCount(COUNT);

	enum Items { START_GAME, QUIT };
	std::string text[COUNT] = { "Start Game", "Quit" };

	for (int i = 0; i < COUNT; i++)
	{
		pItem = new MenuItem(text[i]);
		pItem->SetPosition(Vector2(100, 100 + 50 * i));
		pItem->SetFont(pFont);
		pItem->SetColor(Color::BURLYWOOD);
		pItem->SetSelected(i == 0);
		AddMenuItem(pItem);
	}


	GetMenuItem(START_GAME)->SetOnSelect([this](){
		SetOnRemove([this](){ AddScreen(new LevelSelectScreen()); });
		Exit();
	});

	// bind the Exit method to the quit menu item
	GetMenuItem(QUIT)->SetOnSelect(std::bind(&MainMenuScreen::Exit, this));
}

void MainMenuScreen::Update(const GameTime& gameTime)
{
	bool isSelected = false;
	float alpha = GetAlpha();
	float offset = sinf(gameTime.GetTotalTime() * 10) * 5 + 5;

	for (MenuItem* pItem : GetMenuItems())
	{
		pItem->SetAlpha(alpha);
		isSelected = pItem->IsSelected();
		pItem->SetColor(isSelected ? Color::WHITE : Color::BURLYWOOD);
		pItem->SetTextOffset(isSelected ? Vector2::UNIT_X * offset : Vector2::ZERO);
	}

	MenuScreen::Update(gameTime);
}

void MainMenuScreen::Draw(SpriteBatch& spriteBatch)
{
	spriteBatch.Begin();
	spriteBatch.Draw(m_pBackground, Vector2::ZERO, Color::WHITE * GetAlpha(), Vector2::ZERO,
		Vector2((float)Game::GetScreenWidth() / m_pBackground->GetWidth(),
			(float)Game::GetScreenHeight() / m_pBackground->GetHeight()));
	spriteBatch.Draw(m_pTexture, m_texturePosition, Color::WHITE * GetAlpha(), m_pTexture->GetCenter());
	spriteBatch.Draw(m_pPlayerPlane, Game::GetScreenCenter() + Vector2::UNIT_Y * 130,
		Color::WHITE * GetAlpha(), m_pPlayerPlane->GetCenter(), Vector2(3, 3));
	spriteBatch.Draw(m_pBackground, Vector2(80, 90),
		Color(0, 0, 0, 0.45f * GetAlpha()), Vector2::ZERO, Vector2(0.25f, 0.15f));
	MenuScreen::Draw(spriteBatch);
	spriteBatch.End();
}
