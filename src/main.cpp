/*
 * main.cpp
 *
 *  Created on: December 12, 2026
 *  Author: Shay H. Johnson
 *  Course: CSC450: Programming III
 *  Assignment: Critical Thinking Module 3 -
 *    Integer Pointer Program
 *  Purpose: Demonstrates the entry and validation of integers.
 *  	Demonstrates memory management with pointers, new, and delete.
 *
 */

#include <iostream>
#include <cstdlib>
#include <new>
#include <string>
#include <stdexcept>
#include <cctype>

// Prompts for an integer, reads a full line to prevent leftover buffer tokens,
// validates parsing and trailing characters, and handles EOF cleanly.
int readInteger(const std::string& prompt){

	while(true){
		std::cout << prompt;

		// Reads the entire line so trailing tokens like "12abc" or "12 34" do not
		// leak into later prompts.
		std::string line;
		if(!std::getline(std::cin, line)){
			std::cout << "\nInput stream closed (EOF). Exiting program.\n";
			std::exit(EXIT_FAILURE);
		}

		// Tracks where std::stoi stops parsing digits so trailing characters
		// can be checked.
		std::size_t endPos = 0;
		int value = 0;

		try{
			// Parses a base-10 integer from the start of the line.
			value = std::stoi(line, &endPos, 10);
		}catch(const std::invalid_argument&){
			std::cout << "Invalid input. Please enter a valid integer.\n";
			continue;
		}catch(const std::out_of_range&){
			std::cout << "Input is out of range for an int. Please try again.\n";
			continue;
		}

		// Scans past the parsed number to verify no non-whitespace characters
		// remain on the line.
		bool hasTrailingNonWhitespace = false;
		for(std::size_t i = endPos; i < line.size(); ++i){
			if(!std::isspace(static_cast<unsigned char>(line[i]))){
				hasTrailingNonWhitespace = true;
				break;
			}
		}

		// Rejects lines with extra non-whitespace characters (CWE-20)
		// and re-prompts.
		if(hasTrailingNonWhitespace){
			std::cout << "Invalid input. Enter a single integer with no extra characters.\n";
			continue;
		}

		return value;
	}
}

// Prints a labeled summary of a stack variable's value/address
// and its heap copy's address/value.
void displayValues(const std::string& label, int stackValue,
		const int* stackAddress, const int* heapPointer){

	// Prints section header for readability.
	std::cout << "\n--- " << label << " ---\n";

	// Displays the value stored directly on the stack.
	std::cout << "Stack value: " << stackValue << "\n";

	// Prints the stack address.
	std::cout << "Stack address: " << stackAddress << "\n";

	// Prints the heap address stored inside the pointer variable.
	std::cout << "Heap pointer address: " << heapPointer << "\n";

	// Dereferences the heap pointer to confirm that the heap holds the expected
	// integer copy.
	std::cout << "Dereferenced heap value: " << *heapPointer << "\n";
}

int main() {

	// Reads three validated integers onto the stack.
	const int firstValue = readInteger("Enter the first integer: ");
	const int secondValue = readInteger("Enter the second integer: ");
	const int thirdValue = readInteger("Enter the third integer: ");

	// --- Allocation Section ---
	// Initializes pointers to nullptr before allocating so partial allocations
	// can be cleaned up safely on error.
	int* firstPointer = nullptr;
	int* secondPointer = nullptr;
	int* thirdPointer = nullptr;

	try{
		// Allocates a new int on the heap for each value and initializes
		// it with a copy of that value.
		firstPointer = new int(firstValue);
		secondPointer = new int(secondValue);
		thirdPointer = new int(thirdValue);
	}catch(const std::bad_alloc&){
		// Cleans up any allocation that succeeded before the failure (MEM52-CPP).
		// Deleting nullptr is a safe no-op.
		delete firstPointer;
		firstPointer = nullptr;
		delete secondPointer;
		secondPointer = nullptr;
		delete thirdPointer;
		thirdPointer = nullptr;

		std::cout << "Memory allocation failed. Cleaned up allocations and exiting.\n";
		return EXIT_FAILURE;
	}

	// --- Display Section ---
	// Print stack value, stack address, heap address, and dereferenced heap value
	// for each integer.
	displayValues("First integer", firstValue, &firstValue, firstPointer);
	displayValues("Second integer", secondValue, &secondValue, secondPointer);
	displayValues("Third integer", thirdValue, &thirdValue, thirdPointer);

	// --- Free Section ---
	// Free each heap int with single-object delete (MEM51-CPP) and reset
	// to nullptr to avoid dangling pointers (MEM50-CPP).
	delete firstPointer;
	firstPointer = nullptr;
	delete secondPointer;
	secondPointer = nullptr;
	delete thirdPointer;
	thirdPointer = nullptr;

	std::cout << "\nAll heap memory freed and pointers set to nullptr. Exiting.\n";
	return 0;
}
