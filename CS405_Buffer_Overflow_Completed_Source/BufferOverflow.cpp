// BufferOverflow.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iomanip>
#include <iostream>
#include <limits>  // ADDED: needed to discard an entire invalid input line safely.
#include <string>  // ADDED: explicitly declares std::string.

int main()
{
  std::cout << "Buffer Overflow Example" << std::endl;

  // FIX: The input buffer has room for 20 bytes, including the null terminator.
  // Reading at most 19 characters prevents writes outside the input buffer.
  // Keep account_number unchanged and directly before the input variable.
  const std::string account_number = "CharlieBrown42";
  char user_input[20] = {};  // 19 input characters + terminating '\0'.

  std::cout << "Enter a value (maximum 19 characters): ";

  // FIX: getline limits the read to the size of the array and always
  // null-terminates a successful read. The >> operator had no size limit.
  std::cin.getline(user_input, sizeof(user_input));

  // FIX: If more than 19 characters were entered, getline signals failure
  // instead of writing past the end of user_input.
  if (std::cin.fail())
  {
    if (!std::cin.eof())
    {
      // Clear the error so the rest of the overlong line can be discarded.
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "ERROR: Input is too long (maximum 19 characters). "
                << "Input rejected to prevent buffer overflow." << std::endl;
    }
    else
    {
      // Distinguish missing input from an overlong line.
      std::cout << "ERROR: No input was received." << std::endl;
    }

    // Verify the account number has not been modified even when rejected.
    std::cout << "Account Number = " << account_number << std::endl;
    return 1;
  }

  std::cout << "You entered: " << user_input << std::endl;
  std::cout << "Account Number = " << account_number << std::endl;
  return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu
