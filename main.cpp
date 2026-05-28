// Copyright (c) 2026 Nathan Greenfield. All rights reserved
#include <iostream>
#include <ctime>

#include "play.h"
#include "smcVector.hpp"
//#include "studentTests.cpp"

int main(int argc, const char* argv[])
{
	playPoker(std::cin, std::cout, time(nullptr));
	
	return 0;
}