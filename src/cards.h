// Copyright (c) 2026 Nathan Greenfield. All rights reserved
// Cards.h
// Defines Cards and Poker Hand functionality
#pragma once

#include <ostream>
#include <vector>
#include <random>
#include <sstream>

#include "smcVector.hpp"

// enum to define the suits
enum Suit
{
	CLUBS,
	DIAMONDS,
	HEARTS,
	SPADES
};

// struct that defines an individual card
struct Card
{
	// Default constructor initializes to 2 of clubs
	Card()
	{
		// TODO: Complete function
		mRank = 2;
		mSuit = CLUBS;
	}

	// Non-default constructor
	Card(unsigned rank, Suit suit)
	{
		// TODO: Complete function
		mRank = rank;
		mSuit = suit;
	}

	unsigned mRank;
	Suit mSuit;
};

// Name:
//		Stream output operator for Card (operator<<)
// Input:
//		1. Output stream (by reference) to output to
// 		2. A card struct (by constant reference) to output
// Output:
//		The inputted output stream, by reference
// Side effects:
//		Displays to output stream the card
// Summary:
//		Stream output is in the form of:
//		"2 of Clubs" or "Queen of Hearts"
std::ostream& operator<<(std::ostream& os, const Card& card);

// Name:
//		< comparison operator
// Input:
//		Two card structs (by constant reference) to compare
// Output:
//		None
// Side effects:
//		true if left < right
// Summary:
//		Less than card comparison
bool operator<(const Card& left, const Card& right);

// Name:
//		> comparison operator
// Input:
//		Two card structs (by constant reference) to compare
// Output:
//		None
// Side effects:
//		true if left > right
// Summary:
//		Greater than card comparison
bool operator>(const Card& left, const Card& right);

// Name:
//		createDeck
// Input:
//		1. An SMC Vector of Cards (by reference), should be empty
//			When the function is over this will hold 52 randomly ordered
// 			cards, representing a standard deck of cards.
//		2. A random number generator (by reference) to use for shuffling
//			Specifically a Mersenne Twister Engine
// Output:
//		None
// Side effects:
//		First input will be filled with 52 randomly ordered cards
// Summary:
//		Given an empty ITPVector of Cards, inserts a standard 52 card deck
//		and shuffles it
void createDeck(smcVector<Card>& deck, std::mt19937& g);

class PokerHand
{
public:
	// Name:
	//		Constructor
	// Input:
	//		1. An SMC Vector (by reference) with at least 5 cards
	// Side effects:
	//		Removes 5 cards from back of the input
	// Summary:
	//		Adds 5 cards from the back of the input deck to mHand, and sorts them
	PokerHand(smcVector<Card>& deck);

	// Name:
	//		hasStraight
	// Input:
	//		None
	// Output:
	//		A bool, true if there's a straight in mHand, false if not.
	// Side effects:
	//		None, CONST function
	// Summary:
	//		Determines if there is a straight in mHand, and returns true
	//		if there is. See the assignment write up for more.
	bool hasStraight() const;

	// Name:
	//		hasFlush
	// Input:
	//		None
	// Output:
	//		A bool, true if there's a flush in mHand, false if not.
	// Side effects:
	//		None, CONST function
	// Summary:
	//		Determines if there is a flush in mHand, and returns true
	//		if there is. See the assignment write up for more.
	bool hasFlush() const;

	// Name:
	//		hasFourOfAKind
	// Input:
	//		None
	// Output:
	//		A bool, true if there are 4 of a kind in mHand, false if not.
	// Side effects:
	//		None, CONST function
	// Summary:
	//		Determines if there are 4 of a kind in mHand, and returns true
	//		if there is. See the assignment write up for more.
	bool hasFourOfAKind() const;

	// Name:
	//		hasFullHouse
	// Input:
	//		None
	// Output:
	//		A bool, true if there is a full house in mHand, false if not.
	// Side effects:
	//		None, CONST function
	// Summary:
	//		Determines if there's a full housein mHand,
	//		and returns true if there is. See the assignment write up for more.
	bool hasFullHouse() const;

	// Name:
	//		hasThreeOfAKind
	// Input:
	//		None
	// Output:
	//		A bool, true if there is 3 of a kind in mHand, false if not.
	// Side effects:
	//		None, CONST function
	// Summary:
	//		Determines if there's 3 of a kind in mHand, and returns true if there is.
	//		See the assignment write up for more.
	bool hasThreeOfAKind() const;

	// Name:
	//		hasTwoPairs
	// Input:
	//		None
	// Output:
	//		A bool, true if there are two pair in mHand, false if not.
	// Side effects:
	//		None, CONST function
	// Summary:
	//		Determines if there's two pairs in mHand, and returns true if there is.
	//		See the assignment write up for more.
	bool hasTwoPairs() const;

	// Name:
	//		hasPair
	// Input:
	//		None
	// Output:
	//		A bool, true if there's a pair in mHand, false if not.
	// Side effects:
	//		None, CONST function
	// Summary:
	//		Determines if there's a pair in mHand, and returns true if there is.
	//		See the assignment write up for more.
	bool hasPair() const;

	// Name:
	//		getBestPokerHand
	// Input:
	//		None
	// Output:
	//		A std::string with the name of the best poker hand
	// Side effects:
	//		None
	// Summary:
	//		Uses the other functions to determine the best poker hand,
	//		and returns either the name of the best hand, or "high card"
	//		if there's no hand. See the assignment write up for more.
	std::string getBestPokerHand() const;

	// Name:
	//		Stream output operator for PokerHand (operator<<)
	// Input:
	//		1. Output stream (by reference) to output to
	// 		2. A PokerHand (by constant reference) to output
	// Output:
	//		The inputted output stream, by reference
	// Side effects:
	//		Displays to output stream the PokerHand
	// Summary:
	//		Stream output is in the form of:
	//		"{2 of Clubs, 5 of Diamonds, 10 of Hearts, Jack of Spades, Ace of Clubs}"
	friend std::ostream& operator<<(std::ostream& os, const PokerHand& hand);

private:
	// Name:
	//		sortHand
	// Input:
	//		None
	// Output:
	//		None
	// Side effects:
	//		Changes the order of the mHand cards so they're sorted
	// Summary:
	//		Sorts the hand, and should be used in the constructor.
	void sortHand();

	// Data
	smcVector<Card> mHand;
};
