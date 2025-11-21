// -----------------------------------------------------------------------------
#ifndef MagicBar_H
#define MagicBar_H
// -----------------------------------------------------------------------------

//--INCLUDES--//
#include "ProgressBar.h"

// -----------------------------------------------------------------------------

class MagicBar : public ProgressBar
{
public:
	MagicBar(const sf::Vector2f& pSize, const sf::Font& pFont);

	virtual void processEvents(const sf::Event& pEvent) override;
	virtual void update(float dtAsSeconds = 0.f);

private:
};

// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
#endif // !MagicBar_H