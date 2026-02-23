// BufferOverflow.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iomanip>
#include <iostream>
#include <string>
#include <cstring>
#include <limits>

int main()
{
	std::cout << "Buffer Overflow Example" << std::endl;

	// TODO: The user can type more than 20 characters and overflow the buffer, resulting in account_number being replaced -
	//  even though it is a constant and the compiler buffer overflow checks are on.
	//  You need to modify this method to prevent buffer overflow without changing the account_number
	//  variable, and its position in the declaration. It must always be directly before the variable used for input.
	//  You must notify the user if they entered too much data.

	const std::string account_number = "CharlieBrown42";
	char user_input[20];
	std::string input_line;


	//FIX
	//Store input in input_line for validation before accepting input
	//Use loop that checks input_line for <20 characters
	//If the input is more than 20 characters, prompt user to try again.
	//If the input_line meets the requirements, pass the input into ACTUAL user_input

	while (true)
	{
		std::cout << "Enter a value using no more than 20 characters: ";
		std::getline(std::cin, input_line);

		if (input_line.length() >= sizeof(user_input))
		{
			std::cout << "You've entered too many characters. Try again." << std::endl;
		}
		else
		{
			strncpy_s(user_input, input_line.c_str(), 19);
			user_input[19] = '\0';
			break;
		}
	}

	std::cout << "You entered: " << user_input << std::endl;
	std::cout << "Account Number = " << account_number << std::endl;

	return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu
