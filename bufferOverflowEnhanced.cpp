// bufferOverflowEnhanced.cpp : This file contains the 'main' function. Program execution begins and ends there.
//



#include <iostream>
#include <string>



// Function to validate user input fits in buffer
bool validInputLine(const std::string& input_line, size_t bufferSize)
{
	return input_line.length() < bufferSize;
}


// Function to test input validation
void testsForInputValidation() {

	const size_t bufferSize = 20;

	// Test to check for empty input
	if (validInputLine("", bufferSize))
		std::cout << "Test to check for empty input: PASSED\n";
	else std::cout << "Test to check for empty input: FAILED\n";
	

	// Test to check if input is less than buffer size
	if (!validInputLine("11111111111111111111", bufferSize))
		std::cout << "Test to check if input is too long: PASSED\n";
	else
		std::cout << "Test to check if input is too long: FAILED\n";
	
}


int main()
{
	std::cout << "Buffer Overflow Example" << std::endl;

	//  Originally, the user could type more than 20 characters and overflow the buffer, resulting in account_number being replaced -
	//  even though it is a constant and the compiler buffer overflow checks are on.
	//  This has been modified to prevent buffer overflow without changing the account_number
	//  variable, and its position in the declaration. It must always be directly before the variable used for input.
	//  You must notify the user if they entered too much data.
	const std::string account_number = "CharlieBrown42";
	const size_t inputSize = 20;
	std::string input_line;
	std::string user_input;


	// Loop to get user input.
	// 1. Prompts user for valid input
	// 2. Input is stored in input_line for check
	// 3. Checks if input is empty, prompts user again
	// 4. Checks input length
	// 5. If input is valid, takes input and exits
	// 6. If input is invalid, prompt user again
	while (true)
	{
		std::cout << "Enter a value using no more than 20 characters: ";
		std::getline(std::cin, input_line);

		if (input_line.empty())
		{
			std::cout << "You MUST enter a value. Try again.\n";
		}
		else if (validInputLine(input_line, inputSize))
		{
			user_input = input_line;
			break;
			
		}
		else
		{
			std::cout << "You've entered too many characters. Try again." << std::endl;
		}
	}
	// Print to console
	std::cout << "You entered: " << user_input << std::endl;
	std::cout << "Account Number = " << account_number << std::endl;

	// Tests input validation

	testsForInputValidation();

	return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu