// Copyright (c) 2026 Nathan Greenfield. All rights reserved
#pragma once

#include <iostream>
#include <string>

// Name:
//		playPoker
// Input:
//		1. Input stream (by reference)
//			(is CIN for normal play, but can be a file stream for testing)
//		2. Output stream (by reference)
//			(is COUT for normal play, but can be a file stream for testing)
//		3. A number (unsigned int) to seed the random number generator
// Output:
//		None
// Side effects:
//		None
// Summary:
//		Uses the input stream and output stream to play poker.
//		See the assignment write-up for more
void playPoker(std::istream& in, std::ostream& out, unsigned seed);

// Name:
//		playPoker
// Input:
//		1. Input file name (as const reference)
//			(Used to open the input file stream to pass to the above function)
//		2. Output file name (as const reference)
//			(Used to open the output file stream to pass to the above function)
//		3. A number (unsigned int) to seed the random number generator
//			Just passed to the above function
// Output:
//		None
// Side effects:
//		None
// Summary:
//		Overloaded version that uses file names to open streams and pass to the
//		above function. Used for testing. See the assignment write-up for more.
void playPoker(const std::string& inFile, const std::string& outFile, unsigned seed);
