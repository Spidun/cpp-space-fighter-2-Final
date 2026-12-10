#pragma once

#include "KatanaEngine.h"

using namespace KatanaEngine;

class ControlsScreen : public MenuScreen
{

public:

	ControlsScreen();
	virtual ~ControlsScreen() { }

	virtual void LoadContent(ResourceManager& resourceManager);

	virtual void Update(const GameTime& gameTime);

	virtual void Draw(SpriteBatch& spriteBatch);


private:

	Texture* m_pBackground = nullptr;
	Font* m_pFont = nullptr;

	void GoBack();

};
