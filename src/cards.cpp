// Copyright (c) 2026 Nathan Greenfield. All rights reserved
#include "cards.h"

// For the sort function
#include <algorithm>

PokerHand::PokerHand(smcVector<Card>& deck)
{
	// TODO: Complete function
	for (int i = 0; i < 5; i++)
	{
		mHand.push_back(deck.back());
		deck.pop_back();
	}
	sortHand();
}

std::string PokerHand::getBestPokerHand() const
{
	// TODO: Complete function, fix return value

	if (hasFlush() && hasStraight())
	{
		return "straight flush";
	}
	else if (hasFlush())
	{
		return "flush";
	}
	else if (hasStraight())
	{
		return "straight";
	}
	else if (hasFourOfAKind())
	{
		return "four of a kind";
	}
	else if (hasFullHouse())
	{
		return "full house";
	}
	else if (hasThreeOfAKind())
	{
		return "three of a kind";
	}
	else if (hasTwoPairs())
	{
		return "two pairs";
	}
	else if (hasPair())
	{
		return "pair";
	}
	else
	{
		return "high card";
	}
}

bool PokerHand::hasStraight() const
{
	// TODO: Complete function, fix return value

	return (mHand[0].mRank == mHand[1].mRank - 1 && mHand[0].mRank == mHand[2].mRank - 2 &&
			mHand[0].mRank == mHand[3].mRank - 3 && mHand[0].mRank == mHand[4].mRank - 4);
}

bool PokerHand::hasFlush() const
{
	// TODO: Complete function, fix return value
	return (mHand[0].mSuit == mHand[1].mSuit && mHand[0].mSuit == mHand[2].mSuit &&
			mHand[0].mSuit == mHand[3].mSuit && mHand[0].mSuit == mHand[4].mSuit);
}

bool PokerHand::hasFourOfAKind() const
{
	// TODO: Complete function, fix return value
	return ((mHand[0].mRank == mHand[1].mRank && mHand[0].mRank == mHand[2].mRank &&
			 mHand[0].mRank == mHand[3].mRank) ||
			(mHand[1].mRank == mHand[2].mRank && mHand[1].mRank == mHand[3].mRank &&
			 mHand[1].mRank == mHand[4].mRank));
}

bool PokerHand::hasFullHouse() const
{
	// TODO: Complete function, fix return value
	return ((mHand[0].mRank == mHand[1].mRank && mHand[0].mRank == mHand[2].mRank &&
			 mHand[3].mRank == mHand[4].mRank) ||
			(mHand[4].mRank == mHand[3].mRank && mHand[4].mRank == mHand[2].mRank &&
			 mHand[0].mRank == mHand[1].mRank));
}

bool PokerHand::hasThreeOfAKind() const
{
	// TODO: Complete function, fix return value
	return ((mHand[0].mRank == mHand[1].mRank && mHand[0].mRank == mHand[2].mRank) ||
			(mHand[1].mRank == mHand[2].mRank && mHand[1].mRank == mHand[3].mRank) ||
			(mHand[2].mRank == mHand[3].mRank && mHand[2].mRank == mHand[4].mRank));
}

bool PokerHand::hasTwoPairs() const
{
	// TODO: Complete function, fix return value
	return ((mHand[0].mRank == mHand[1].mRank && mHand[2].mRank == mHand[3].mRank) ||
			(mHand[1].mRank == mHand[2].mRank && mHand[3].mRank == mHand[4].mRank) ||
			(mHand[0].mRank == mHand[1].mRank && mHand[3].mRank == mHand[4].mRank));
}

bool PokerHand::hasPair() const
{
	// TODO: Complete function, fix return value
	return (mHand[0].mRank == mHand[1].mRank || mHand[1].mRank == mHand[2].mRank ||
			mHand[2].mRank == mHand[3].mRank || mHand[3].mRank == mHand[4].mRank);
}

void PokerHand::sortHand()
{
	// TODO: Complete function
	for (int i = 0; i < mHand.size(); i++)
	{
		for (int j = i + 1; j < mHand.size(); j++)
		{
			if (mHand[j] < mHand[i])
			{
				Card temp;
				temp = mHand[j];
				mHand[j] = mHand[i];
				mHand[i] = temp;
			}
		}
	}
}

void createDeck(smcVector<Card>& deck, std::mt19937& g)
{
	// TODO: Complete function
	Suit suits[4] = {CLUBS, DIAMONDS, HEARTS, SPADES};
	unsigned rank[13] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
	for (Suit s : suits)
	{
		for (unsigned r : rank)
		{
			deck.push_back(Card(r, s));
		}
	}
	// Shuffle the deck
	// LEAVE THIS HERE!
	std::sort(&deck[0], &deck[0] + deck.size());
	std::shuffle(&deck[0], &deck[0] + deck.size(), g);
}

std::ostream& operator<<(std::ostream& os, const Card& card)
{
	// TODO: Complete function
	std::string output1;
	std::string output2;
	if (card.mRank == 11)
	{
		output1 = "Jack of ";
	}
	else if (card.mRank == 12)
	{
		output1 = "Queen of ";
	}
	else if (card.mRank == 13)
	{
		output1 = "King of ";
	}
	else if (card.mRank == 14)
	{
		output1 = "Ace of ";
	}
	else
	{
		std::ostringstream rank;
		rank << card.mRank;
		output1 = (rank.str()) + " of ";
	}
	if (card.mSuit == CLUBS)
	{
		output2 = "Clubs";
	}
	if (card.mSuit == DIAMONDS)
	{
		output2 = "Diamonds";
	}
	if (card.mSuit == HEARTS)
	{
		output2 = "Hearts";
	}
	if (card.mSuit == SPADES)
	{
		output2 = "Spades";
	}
	os << (output1 + output2);
	return os;
}

bool operator<(const Card& left, const Card& right)
{
	// TODO: Complete function, fix return value
	bool result = false;
	if (left.mRank < right.mRank)
	{
		result = true;
	}
	else if (left.mRank == right.mRank)
	{
		result = (left.mSuit < right.mSuit);
	}
	else
	{
		result = false;
	}
	return result;
}

bool operator>(const Card& left, const Card& right)
{
	// TODO: Complete function, fix return value
	return (!(left < right));
}

std::ostream& operator<<(std::ostream& os, const PokerHand& hand)
{
	// TODO: Complete function
	std::ostringstream out;
	os << "{ ";
	for (int i = 0; i < (hand.mHand).size(); i++)
	{
		out << (hand.mHand)[i];
		out << ", ";
	}
	std::string output = out.str();
	output.pop_back();
	output.pop_back();
	os << output;
	os << " }";
	return os;
}
