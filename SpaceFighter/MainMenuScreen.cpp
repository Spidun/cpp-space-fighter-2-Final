
#include "MainMenuScreen.h"
#include "GameplayScreen.h"
#include "LevelSelectScreen.h"
#include "ControlsScreen.h"

bool MainMenuScreen::s_musicOn = false;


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
	if (!s_musicOn)
	{
		AudioSample* pMusic = resourceManager.Load<AudioSample>("Audio\\Music\\AdvanceAustralia.ogg");
		pMusic->SetLooping();
		pMusic->SetVolume(0.5f);
		pMusic->Play();
		s_musicOn = true;
	}

	m_pBackground = resourceManager.Load<Texture>("Textures\\MenuClouds.png");

	// Logo
	m_pTexture = resourceManager.Load<Texture>("Textures\\LogoCommand.png");
	m_texturePosition = Game::GetScreenCenter() - Vector2::UNIT_Y * 150;
	m_pPlayerPlane = resourceManager.Load<Texture>("Textures\\PlayerShip.png");

	// Create the menu items
	const int COUNT = 3;
	MenuItem *pItem;
	Font::SetLoadSize(40, true);
	Font *pFont = resourceManager.Load<Font>("Fonts\\ColdCLassic.ttf");

	SetDisplayCount(COUNT);

	enum Items { START_GAME, CONTROLS, QUIT };
	std::string text[COUNT] = { "Start Game", "Controls", "Quit" };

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

	GetMenuItem(CONTROLS)->SetOnSelect([this](){
		SetOnRemove([this](){ AddScreen(new ControlsScreen()); });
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
		Color(0, 0, 0, 0.45f * GetAlpha()), Vector2::ZERO, Vector2(0.25f, 0.19f));
	MenuScreen::Draw(spriteBatch);
	spriteBatch.End();
}
