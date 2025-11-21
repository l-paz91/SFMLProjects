// -----------------------------------------------------------------------------

//--INCLUDES--//
#include <iostream>
#include <iomanip>
#include <sstream>
#include <SFML/Window/Keyboard.hpp>

#include "ProgressBar.h"

// -----------------------------------------------------------------------------

ProgressBar::ProgressBar(const sf::Vector2f& pSize, const sf::Font& pFont)
	: mRect({ pSize })
	, mFillRect({ pSize })
	, mFillAmountText(pFont, "", 25)
	, mRefillTimer(0.f)
	, mMaxFillAmount(100.f)
	, mCurrentFillAmount(mMaxFillAmount)
	, mIsEmpty(false)
	, mIsRefilling(false)
{
	// set up the outline rect
	mRect.setOutlineColor(sf::Color::White);
	mRect.setFillColor(sf::Color::Transparent);
	mRect.setPosition({ 100.f, 50.f });
	mRect.setOutlineThickness(5.f);

	// set up the fill rect
	mFillRect.setPosition(mRect.getPosition());
	mFillRect.setFillColor(sf::Color::Green);
	mFillRect.setSize({ pSize.x, pSize.y });

	mFillAmountText.setFillColor(sf::Color::White);
	mFillAmountText.setPosition({ mRect.getPosition().x, mRect.getPosition().y - 40.f });
	updateFillAmountText();
}

// -----------------------------------------------------------------------------

void ProgressBar::processEvents(const sf::Event& pEvent)
{}

// -----------------------------------------------------------------------------

void ProgressBar::update(float dtAsSeconds /*= 0.f*/)
{}

// -----------------------------------------------------------------------------

void ProgressBar::render(sf::RenderWindow& pWindow)
{
	pWindow.draw(mFillRect);
	pWindow.draw(mRect);
	pWindow.draw(mFillAmountText);
}

// -----------------------------------------------------------------------------

void ProgressBar::updateFillAmountText()
{
	// I don't like decimals here, so cast to int
	const int currentFill = static_cast<int>(mCurrentFillAmount);
	const int maxFill = static_cast<int>(mMaxFillAmount);

	std::stringstream ss;
	ss << currentFill << " / " << maxFill;

	mFillAmountText.setString(ss.str());
}

// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------