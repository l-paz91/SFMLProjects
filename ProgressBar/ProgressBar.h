// -----------------------------------------------------------------------------
#ifndef ProgressBar_H
#define ProgressBar_H
// -----------------------------------------------------------------------------

//--INCLUDES--//
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>

// -----------------------------------------------------------------------------

class ProgressBar
{
public:
	ProgressBar(const sf::Vector2f& pSize, const sf::Font& pFont);
	virtual ~ProgressBar() {}

	virtual void processEvents(const sf::Event& pEvent);
	virtual void update(float dtAsSeconds = 0.f);
	virtual void render(sf::RenderWindow& pWindow);

	virtual void updateFillAmountText();

protected:
	sf::RectangleShape mRect;
	sf::RectangleShape mFillRect;
	sf::Text mFillAmountText;
	double mRefillTimer;
	double mMaxFillAmount;
	double mCurrentFillAmount;
	bool mIsEmpty;
	bool mIsRefilling;
};

// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
#endif // !ProgressBar_H