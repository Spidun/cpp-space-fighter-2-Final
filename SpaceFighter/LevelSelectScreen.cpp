
#include "LevelSelectScreen.h"
#include "MainMenuScreen.h"
#include "GameplayScreen.h"


LevelSelectScreen::LevelSelectScreen()
{
	SetTransitionInTime(0.5f);
	SetTransitionOutTime(0.5f);

	Show();
}

void LevelSelectScreen::LoadContent(ResourceManager& resourceManager)
{
	m_pBackground = resourceManager.Load<Texture>("Textures\\MenuClouds.png");

	const int COUNT = 3;
	MenuItem* pItem;
	Font::SetLoadSize(40, true);
	Font* pFont = resourceManager.Load<Font>("Fonts\\ColdCLassic.ttf");

	SetDisplayCount(COUNT);

	enum Items { LEVEL_1, LEVEL_2, BACK };
	std::string text[COUNT] = { "Level 1", "Level 2", "Back" };

	for (int i = 0; i < COUNT; i++)
	{
		pItem = new MenuItem(text[i]);
		pItem->SetPosition(Vector2(100, 250 + 50 * i));
		pItem->SetFont(pFont);
		pItem->SetColor(Color::ORANGERED);
		pItem->SetSelected(i == 0);
		AddMenuItem(pItem);
	}

	GetMenuItem(LEVEL_1)->SetOnSelect([this]() { StartLevel1(); });
	GetMenuItem(LEVEL_2)->SetOnSelect([this]() { StartLevel2(); });
	GetMenuItem(BACK)->SetOnSelect([this]() { GoBack(); });
}

void LevelSelectScreen::Update(const GameTime& gameTime)
{
	float alpha = GetAlpha();
	float offset = sinf(gameTime.GetTotalTime() * 10) * 5 + 5;

	for (MenuItem* pItem : GetMenuItems())
	{
		pItem->SetAlpha(alpha);

		if (pItem->IsSelected())
		{
			pItem->SetColor(Color::WHITE);
			pItem->SetTextOffset(Vector2(offset, 0));
		}
		else
		{
			pItem->SetColor(Color::ORANGERED);
			pItem->SetTextOffset(Vector2::ZERO);
		}
	}

	MenuScreen::Update(gameTime);
}

void LevelSelectScreen::Draw(SpriteBatch& spriteBatch)
{
	float width = (float)Game::GetScreenWidth();
	float height = (float)Game::GetScreenHeight();
	Vector2 scale(width / m_pBackground->GetWidth(), height / m_pBackground->GetHeight());

	spriteBatch.Begin();
	spriteBatch.Draw(m_pBackground, Vector2::ZERO, Color::WHITE * GetAlpha(), Vector2::ZERO, scale);
	spriteBatch.Draw(m_pBackground, Vector2(80, 235), Color(0, 0, 0, 0.45f * GetAlpha()), Vector2::ZERO, Vector2(0.25f, 0.21f));
	MenuScreen::Draw(spriteBatch);
	spriteBatch.End();
}

void LevelSelectScreen::StartLevel1()
{
	al_stop_samples();
	MainMenuScreen::s_musicOn = false;

	SetOnRemove([this]() { AddScreen(new GameplayScreen(0)); });
	Exit();
}

void LevelSelectScreen::StartLevel2()
{
	al_stop_samples();
	MainMenuScreen::s_musicOn = false;

	SetOnRemove([this]() { AddScreen(new GameplayScreen(1)); });
	Exit();
}

void LevelSelectScreen::GoBack()
{
	SetOnRemove([this]() { AddScreen(new MainMenuScreen()); });
	Exit();
}
