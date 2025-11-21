// -----------------------------------------------------------------------------

//--INCLUDES--//
#include <iostream>
#include <SFML/Window/Keyboard.hpp>

#include "MagicBar.h"

// -----------------------------------------------------------------------------

MagicBar::MagicBar(const sf::Vector2f& pSize, const sf::Font& pFont)
	: ProgressBar(pSize, pFont)
{
	mFillRect.setFillColor(sf::Color::Red);
}

// -----------------------------------------------------------------------------

void MagicBar::processEvents(const sf::Event& pEvent)
{
	if (const sf::Event::KeyReleased* keyReleaseEvent = pEvent.getIf<sf::Event::KeyReleased>())
	{
		// space bar is released- use all magic
		if (keyReleaseEvent->code == sf::Keyboard::Key::Space)
		{
			if (mIsEmpty)
			{
				std::cout << "Space bar released: Not enough magic!" << std::endl;
				return;
			}
			else if (mIsRefilling)
			{
				std::cout << "Space bar released: Magic is currently refilling!" << std::endl;
				return;
			}

			std::cout << "Space bar released: Using all magic!" << std::endl;
			mCurrentFillAmount = 0;
			mIsEmpty = true;

			const float xSize = mRect.getSize().x;
			mFillRect.setSize({ xSize, 0.f });
			updateFillAmountText();
		}
		// R key is released - refill magic
		else if (keyReleaseEvent->code == sf::Keyboard::Key::R)
		{
			std::cout << "R key released: Refilling all magic!" << std::endl;
			mCurrentFillAmount = mMaxFillAmount;
			mIsEmpty = false;

			const float xSize = mRect.getSize().x;
			mFillRect.setSize({ xSize, mRect.getSize().y });
			updateFillAmountText();
		}
		// S key is released - refill over time
		else if (keyReleaseEvent->code == sf::Keyboard::Key::S)
		{
			if (!mIsEmpty)
			{
				std::cout << "S key released: Magic is not empty, cannot refill slowly!" << std::endl;
				return;
			}
			else if (mIsRefilling)
			{
				std::cout << "S key released: Magic is already refilling!" << std::endl;
				return;
			}

			std::cout << "S key released: Refilling magic slowly!" << std::endl;
			mIsRefilling = true;
		}
	}
}

// -----------------------------------------------------------------------------

void MagicBar::update(float dtAsSeconds /*= 0.f*/)
{
	if (mIsRefilling)
	{
		// increase the fill amount by smoothly
		// for demo purposes, it takes 10 seconds to refill completely
		const double calculatedIncrease = (mMaxFillAmount / 10.f) * dtAsSeconds;
		mCurrentFillAmount += calculatedIncrease;

		if (mCurrentFillAmount >= mMaxFillAmount)
		{
			mCurrentFillAmount = mMaxFillAmount;
			mIsRefilling = false;
		}

		// update the fillRect
		const double fillRatio = mCurrentFillAmount / mMaxFillAmount;
		const float xSize = mRect.getSize().x * static_cast<float>(fillRatio);
		const float ySize = mRect.getSize().y;
		mFillRect.setSize({ xSize, ySize });
		updateFillAmountText();
	}
}

// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------