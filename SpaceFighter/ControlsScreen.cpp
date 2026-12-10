
#include "ControlsScreen.h"
#include "MainMenuScreen.h"


ControlsScreen::ControlsScreen()
{
	SetTransitionInTime(0.5f);
	SetTransitionOutTime(0.5f);

	Show();
}

void ControlsScreen::LoadContent(ResourceManager& resourceManager)
{
	m_pBackground = resourceManager.Load<Texture>("Textures\\MenuClouds.png");

	Font::SetLoadSize(40, true);
	m_pFont = resourceManager.Load<Font>("Fonts\\ColdCLassic.ttf");

	SetDisplayCount(1);

	MenuItem* pBack = new MenuItem("Back");
	pBack->SetPosition(Vector2(100, 450));
	pBack->SetFont(m_pFont);
	pBack->SetColor(Color::WHITE);
	pBack->SetSelected(true);
	AddMenuItem(pBack);

	pBack->SetOnSelect([this]() { GoBack(); });
}

void ControlsScreen::Update(const GameTime& gameTime)
{
	float offset = sinf(gameTime.GetTotalTime() * 10) * 5 + 5;

	for (MenuItem* pItem : GetMenuItems())
	{
		pItem->SetAlpha(GetAlpha());
		pItem->SetTextOffset(Vector2(offset, 0));
	}

	MenuScreen::Update(gameTime);
}

void ControlsScreen::Draw(SpriteBatch& spriteBatch)
{
	float width = (float)Game::GetScreenWidth();
	float height = (float)Game::GetScreenHeight();
	Vector2 scale(width / m_pBackground->GetWidth(), height / m_pBackground->GetHeight());

	std::string title = "Controls";
	std::string move = "Arrow Keys - Move";
	std::string shoot = "Space - Shoot";

	spriteBatch.Begin();
	spriteBatch.Draw(m_pBackground, Vector2::ZERO, Color::WHITE * GetAlpha(), Vector2::ZERO, scale);
	spriteBatch.Draw(m_pBackground, Vector2(80, 140), Color(0, 0, 0, 0.45f * GetAlpha()), Vector2::ZERO, Vector2(0.32f, 0.41f));
	spriteBatch.DrawString(m_pFont, &title, Vector2(100, 150), Color::ORANGERED * GetAlpha());
	spriteBatch.DrawString(m_pFont, &move, Vector2(100, 250), Color::WHITE * GetAlpha());
	spriteBatch.DrawString(m_pFont, &shoot, Vector2(100, 310), Color::WHITE * GetAlpha());
	MenuScreen::Draw(spriteBatch);
	spriteBatch.End();
}

void ControlsScreen::GoBack()
{
	SetOnRemove([this]() { AddScreen(new MainMenuScreen()); });
	Exit();
}
