// Copyright (c) 2024 Nathan Greenfield. All rights reserved

#pragma once
#include <sstream>
#include <ostream>
#include <string>

//set initial capacity of vector
const unsigned INITIAL_CAPACITY = 10;
//set the scale for the vector's container to grow
const unsigned CAPACITY_MULTIPLIER = 2;
template <typename T>

class smcVector
{
	//set initial capacity of vector
	const unsigned INITIAL_CAPACITY = 10;
	//set the scale for the vector's container to grow
	const unsigned CAPACITY_MULTIPLIER = 2;

public:
	// Function: Constructor
	// Purpose: Initializes the SMC vector to have a
	// capacity of INITIAL_SIZE and a size of 0.
	// It also dynamically allocates the underlining array data
	// Input: None
	// Returns: Nothing

	smcVector()
	{
		// initializes the vector's capacity to initial capacity
		mCap = INITIAL_CAPACITY;
		//ibid size to 0
		mSize = 0;
		//dynamically allocates the underlying array data
		mTpl = new T[mCap];
	}

	// Function: Parameter Constructor
	// Purpose: Initializes the SMC vector to have a
	// capacity of inputted value.
	// It also dynamically allocates the underlining array data
	// Input: Unsigned integer
	// Returns: Nothing
	smcVector(unsigned inCapacity)
	{
		//set the vector's capacity to be the input capacity
		mCap = inCapacity;
		//set the size of the vector to zero
		mSize = 0;
		//dynamically allocates the underlying array data
		mTpl = new T[mCap];
	}

	// Function: Copy Constructor
	// Purpose: Initializes the SMC vector to have a
	// copy of the inputted vector
	// Input: Another smcVector
	// Returns: Nothing
	smcVector(const smcVector<T>& other)
	{
		// Set the new capacity to the other's size
		mCap = other.size();
		//set the size to zero
		mSize = 0;
		// create a new array with the new capacity
		mTpl = new T[mCap];
		//iterate over the other vector and push_back items to the new vector
		for (int i = 0; i < other.size(); i++)
		{
			push_back(other[i]);
		}
	}

	// Function: Assignment operator
	// Purpose: Clears the current vector and sets
	// the vector to have a copy of the inputted vector
	// Input: Another smcVector
	// Returns: Nothing
	smcVector<T>& operator=(const smcVector<T>& other)
	{
		// call the clear function
		clear();
		//delete the current array
		delete[] mTpl;
		// Set the new capacity to the other's size
		mCap = other.size();
		//set the size to zero
		mSize = 0;
		// create a new array with the new capacity
		mTpl = new T[mCap];
		//iterate over the other vector and push_back items to the new vector
		for (int i = 0; i < other.size(); i++)
		{
			push_back(other[i]);
		}
		return *this;
	}

	// Function: Destructor
	// Purpose: Deletes the underlying array and
	// sets size/capacity to zero
	// Input: None
	// Returns: Nothing
	~smcVector()
	{
		// TODO fix this
		delete[] mTpl;
		mTpl = nullptr;
		mCap = 0;
		mSize = 0;
	}

	// Function: clear
	// Purpose: Empties the current vector
	// Input: None
	// Returns: None
	void clear()
	{
		// call delete[] on the underlying array
		delete[] mTpl;
		// create a new underlying array using the old capacity
		mTpl = new T[mCap];
		// set size back to zero
		mSize = 0;
	}

	// Function: empty
	// Purpose: Returns true if the vector is empty
	// Input: None
	// Returns: Boolean
	bool empty() const
	{
		// if mSize == 0 this function will return true
		return (!bool(mSize));
	}

	// Function: capacity
	// Purpose: Returns the current capacity of the underlying array data
	// Input: None
	// Returns: Capacity of underlying array data
	unsigned capacity() const
	{
		return mCap; 
	}

	// Function: size
	// Purpose: Returns the current size of the vector
	// Input: None
	// Returns: Size of vector
	unsigned size() const
	{
		// TODO fix this and return value
		return mSize;
	}

	// Function: data
	// Purpose: Returns the pointer to the underlying array
	// Input: None
	// Returns: T*
	T* data() const
	{
		// TODO fix this and return value
		return mTpl;
	}

	// Function: Subscript operator (read/write version)
	// Purpose: Grabs the specified index from vector
	// Causes an error if the index is out of bounds
	// Input: Index to access
	// Returns: Value at index, by reference
	T& operator[](unsigned index)
	{
		// If index >= size -> throws exception
		if (index < 0 || index >= mSize)
		{
			throw std::out_of_range("There are no elements at that index!");
		}
		else
			//returns the value at the requested index
		{
			return mTpl[index];
		}
	}
	

	// Function: Subscript operator (read-only version)
	// Purpose: Grabs the specified index from vector
	// Causes an error if the index is out of bounds
	// Input: Index to access
	// Returns: Value at index, by reference
	const T& operator[](unsigned index) const
	{
		// If index >= size -> throws exception
		if (index < 0 || index >= mSize)
		{
			throw std::out_of_range("There are no elements at that index!");
		}

		else
		//returns the value at the requested index

		{
			return mTpl[index];
		}
	}

	

	// Function: push_back
	// Purpose: Adds the specified element to the end of the smcVector
	// It automatically reallocates the underlying array if we are
	// going over capacity
	// Input: Value to add (by const reference)
	// Returns: Nothing
	void push_back(const T& value)
	{
		//if not at capacity (size smaller than capacity)
		if (mSize < mCap)
		{
			//place an element at index size
			mTpl[mSize] = value;
			//increment the size by 1
			mSize = mSize + 1;
		}
		else
			//at capacity
		{
			//grows array's capacity by the multiplier
			mCap = mCap * CAPACITY_MULTIPLIER;
			//Dynamically allocate a new underlying array w/new capacity
			T* newTpl = new T[mCap];
			//copy the data from the old array to the new array
			for (int i = 0; i < mSize; i++)
			{
				newTpl[i] = mTpl[i];
			}
			//delete the old array
			delete[] mTpl;
			// set the pointer to the new array
			mTpl = newTpl;
			// add an element at index size
			mTpl[mSize] = value;
			// increment size by 1
			mSize = mSize + 1;
		}
	}

	// Function: back
	// Purpose: Returns the current last element in the vector
	// Does not remove this element from the vector
	// Causes an error if there are no elements in the vector
	// Input: Nothing
	// Returns: Value at back of vector, by reference
	T& back()
	{
		// if size == 0 -> throw exception
		if (mSize <= 0)
		{
			throw std::out_of_range("No element in the vector");
		}
		else
		// return the element at size - 1
		{
			return mTpl[mSize-1];
		}
	}

	// Function: pop_back
	// Purpose: Removes the last element from the smcVector
	// Causes an error if there are no elements in the vector
	// Input: Nothing
	// Returns: Nothing
	void pop_back()
	{
		// If the vector is empty -> throw exception
		if (mSize == 0)
		{
			throw std::out_of_range("Empty vector");
		}
		else
			//decrement size by 1
		{
			mSize = mSize - 1;
		}
	}

	// Function: Output Stream Operator
	// Purpose: Prints the contents of the vector to the provided stream
	// Written in the format of {x, y, ..., z}
	// Input: Stream to write to, vector to write
	// Output: Stream after values are written
	friend std::ostream& operator<<(std::ostream& os, const smcVector<T>& vector)
	{
		// From the card.cpp
		std::string out = "";
		//force cast { to string
		out = out + std::string( "{");
		for (int i = 0; i < vector.size(); i++)
		{
			out = out + vector[i];
			out = out + ", ";
		}
		out.pop_back();
		out.pop_back();
		// force cast } to string
		out = out + std::string("}");
		os << out;
		return os;
	}

private:
	// number of elements the vector can hold
	unsigned mCap;
	// number of elements currently in the vector
	unsigned mSize;
	//memory address of the array on the heap
	T* mTpl;
};