#pragma once

#include "KatanaEngine.h"

using namespace KatanaEngine;

class LevelSelectScreen : public MenuScreen
{

public:

	LevelSelectScreen();
	virtual ~LevelSelectScreen() { }

	virtual void LoadContent(ResourceManager& resourceManager);

	virtual void Update(const GameTime& gameTime);

	virtual void Draw(SpriteBatch& spriteBatch);


private:

	Texture* m_pBackground = nullptr;

	void StartLevel1();
	void StartLevel2();
	void GoBack();

};
