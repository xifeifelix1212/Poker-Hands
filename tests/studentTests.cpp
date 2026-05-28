// Copyright (c) 2024 Nathan Greenfield. All rights reserved
#include "catch.hpp"

#include "cards.h"
#include "play.h"
#include "smcVector.hpp"

// Your tests
TEST_CASE("Vector tests", "[student]")
{
	// Complete tests are worth 2 points for each test

	SECTION("Default constructor, size, capacity")
	{
		//Create a new vector
		smcVector<int> test;
		REQUIRE((test.capacity() == INITIAL_CAPACITY));
		REQUIRE(test.size() == 0);
	}

	SECTION("Parameterized constructor, size, capacity")
	{
		const int cap = 101;
		smcVector<int> test(cap);
		REQUIRE(test.capacity() == cap);
		REQUIRE(test.size() == 0);
		// TODO: Tests go here
	}

	SECTION("Push_back x1, back, pop_back")
	{
		// Push_back 
		smcVector<int> test;
		test.push_back(2);
		REQUIRE((test.capacity() == INITIAL_CAPACITY));
		REQUIRE(test.size() == 1);
		//Back
		int* testptr = test.data();
		//get the element at the end of the underlying array
		REQUIRE(testptr[test.size() - 1] == 2);
		//pop_back
		test.pop_back();
		REQUIRE(test.size() == 0);

	}

	SECTION("Push_back x3, operator[]")
	{
		// Push_back
		smcVector<int> test;
		int* testptr = test.data();
		std::string errMessage;
		
		test.push_back(2);
		test.push_back(3);
		test.push_back(4);
		REQUIRE((test.capacity() == INITIAL_CAPACITY));
		REQUIRE(test.size() == 3);
		//Back
		
		//get the element at the end of the underlying array
		REQUIRE(testptr[test.size() - 1] == 4);
		//operator []
		REQUIRE(testptr[0] == 2);
		REQUIRE(testptr[1] == 3);
		REQUIRE(testptr[2] == 4);
		
		try
		{
			//supposed to throw an exception that is catched
			test[-1];
		}
		catch (const std::out_of_range& e)
		{
			std::ostringstream oss;
			oss << e.what();
			errMessage = oss.str();
		}
		REQUIRE(errMessage == "There are no elements at that index!");
	}

	SECTION("Push_back (over capacity), size, capacity")
	{

		// TODO: Tests go here
		// Push_back
		smcVector<int> test(3);
		int* testArr = new int[4];
		test.push_back(1);
		test.push_back(2);
		test.push_back(3);
		test.push_back(4);
		for (int i = 0; i < 4; i++)
		{
			testArr[i] = (test.data())[i];
			
		}
		
		
		REQUIRE((test.capacity() == 3*CAPACITY_MULTIPLIER));
		REQUIRE(test.size() == 4);
		//Back

		//get the element at the end of the underlying array
		
		
		
	}

	SECTION("Push_back (over capacity), operator[]")
	{
		smcVector<int> test(3);
		int* testArr = new int[4];
		test.push_back(1);
		test.push_back(2);
		test.push_back(3);
		test.push_back(4);
		for (int i = 0; i < 4; i++)
		{
			testArr[i] = (test.data())[i];
			REQUIRE(testArr[i] == test[i]);
		}

		REQUIRE((test.capacity() == 3 * CAPACITY_MULTIPLIER));
		REQUIRE(test.size() == 4);
		std::string errMessage;
		try
		{
			//case for invalid index
			test[4];
		}
		catch (const std::out_of_range& e)
		{
			std::ostringstream oss;
			oss << e.what();
			errMessage = oss.str();
		}
		REQUIRE(errMessage == "There are no elements at that index!");
		delete[] testArr;
	}

	SECTION("Push_back, pop_back, back, operator[], exceptions")
	{
		//Push_back and operator[]
		smcVector<int> test(3);
		std::string errMessage;
		int* testArr = new int[4];
		test.push_back(1);
		test.push_back(2);
		test.push_back(3);
		test.push_back(4);
		for (int i = 0; i < 4; i++)
		{
			testArr[i] = (test.data())[i];
			REQUIRE(testArr[i] == test[i]);
		}

		REQUIRE((test.capacity() == 3 * CAPACITY_MULTIPLIER));
		REQUIRE(test.size() == 4);
		//pop_back
		try
		{
			test.pop_back();
			test.pop_back();
			test.pop_back();
			test.pop_back();
		}
		catch (const std::out_of_range& e)
		{
			errMessage = e.what();
			REQUIRE(errMessage == "");
			REQUIRE(test.size() == 0);
		}
		try
		{
			test.pop_back();
		}
		catch (const std::out_of_range& e)
		{
			errMessage = e.what();
			REQUIRE(errMessage == "Empty vector");
		}
		//back
		try
		{
			int element = test.back();
		}
		catch (const std::out_of_range& e)
		{
			errMessage = e.what();
			REQUIRE(errMessage == "No element in the vector");
		}
		test.push_back(1);
		test.push_back(2);
		REQUIRE(test.back() == 2);
		errMessage = "";
		try
		{
			//case for index beyond the allocated element
			test[2];
		}
		catch (const std::out_of_range& e)
		{
			std::ostringstream oss;
			oss << e.what();
			errMessage = oss.str();
		}
		REQUIRE(errMessage == "There are no elements at that index!");
		delete[] testArr;

	}

	SECTION("Push_back (over capacity), operator[] (with assignment)")
	{

		smcVector<int> test(3);
		int* testArr = new int[4];
		test.push_back(1);
		test.push_back(2);
		test.push_back(3);
		test.push_back(4);
		for (int i = 0; i < 4; i++)
		{
			test[i] = i + 5;
			testArr[i] = (test.data())[i];
			REQUIRE(testArr[i] == test[i]);
		}
		delete[] testArr;
	}

	SECTION("Clear")
	{
		smcVector<int> test(3);
		int* testArr = new int[4];
		test.push_back(1);
		test.push_back(2);
		test.push_back(3);
		test.push_back(4);
		unsigned originalCapacity = test.capacity();
		//check contents
		for (int i = 0; i < 4; i++)
		{
			test[i] = i + 5;
			testArr[i] = (test.data())[i];
			REQUIRE(testArr[i] == test[i]);
		}
		delete[] testArr;
		test.clear();
		//size must be set to 0
		REQUIRE(test.size() == 0);
		//capacity must not change
		REQUIRE(test.capacity() == originalCapacity);
	}

	SECTION("Destructor")
	{
		smcVector<int>* test = new smcVector<int>(3);
		test->push_back(6);
		test->push_back(7);
		test->push_back(8);
		test->push_back(9);
		for (int i = 0; i < 4; i++)
		{
			REQUIRE ((*test)[i] == i + 6 );
		}
		test->~smcVector();
		REQUIRE(test->data() == nullptr);
		REQUIRE(test->capacity() == 0);
		REQUIRE(test->size() == 0);
		delete test;
	}

	SECTION("Copy constructor deep copies")
	{
		smcVector<int> test(3);
		test.push_back(1);
		test.push_back(2);
		test.push_back(3);
		test.push_back(4);
		unsigned originalCapacity = test.capacity();
		unsigned originalSize = test.size();
		//apply copy constructor on another vector
		smcVector<int> other(test);
		//test for memory address
		REQUIRE(other.data() != test.data());
		//Test for capacity
		REQUIRE(other.capacity() == originalSize);
		//Test for size
		REQUIRE(other.size() == originalSize);
		//Check the copied contents
		for (int i = 0; i < other.size(); i++)
		{
			REQUIRE(other[i] == test[i]);
		}


	}

	SECTION("Assignment operator deep copies")
	{
		smcVector<int> test(3);
		test.push_back(1);
		test.push_back(2);
		test.push_back(3);
		test.push_back(4);
		unsigned originalCapacity = test.capacity();
		unsigned originalSize = test.size();
		//apply copy constructor on another vector
		smcVector<int> other(999);
		int* originalptr = other.data();
		//overwrite into the vector other
		other = test;
		//test for memory address
		REQUIRE(other.data() != test.data());
		REQUIRE(other.data() != originalptr);
		//Test for capacity
		REQUIRE(other.capacity() == originalSize);
		//Test for size
		REQUIRE(other.size() == originalSize);
		//Check the copied contents
		for (int i = 0; i < other.size(); i++)
		{
			REQUIRE(other[i] == test[i]);
		}
	}

	// Complete tests for this section is worth 22 points
}