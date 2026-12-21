// NumericOverflows.cpp : Program entry point and tests for numeric overflows.
// Updated to use range-checked addition/subtraction from NumericFunctions.h.

#include <iostream>     // std::cout
#include <limits>       // std::numeric_limits
#include <string>       // std::string
#include <typeinfo>     // typeid
#include "NumericFunctions.h"

// Unary + converts character-like values to numeric output when possible.
// NumericResult<T> reports a range error and retains the last safe result.

template <typename T>
void test_overflow()
{
    // START DO NOT CHANGE
    //  how many times will we iterate
    const unsigned long int steps = 5;
    // how much will we add each step (result should be: start + (increment * steps))
    const T increment = std::numeric_limits<T>::max() / steps;
    // whats our starting point
    const T start = 0;

    std::cout << "Overflow Test of Type = " << typeid(T).name() << std::endl;
    // END DO NOT CHANGE

    // Changed: inspect the returned status before displaying the numeric result.
    std::cout << "\tAdding Numbers Without Overflow (" << +start << ", "
              << +increment << ", " << steps << ") = ";
    const NumericResult<T> safe_result = add_numbers<T>(start, increment, steps);
    std::cout << "Overflow: " << std::boolalpha << safe_result.range_error
              << ", Result: " << +safe_result.value << std::endl;

    std::cout << "\tAdding Numbers With Overflow (" << +start << ", "
              << +increment << ", " << (steps + 1) << ") = ";
    const NumericResult<T> overflow_result = add_numbers<T>(start, increment, steps + 1);
    std::cout << "Overflow: " << std::boolalpha << overflow_result.range_error
              << ", Result: " << +overflow_result.value;
    if (overflow_result.range_error)
    {
        std::cout << " (last safe value; operation stopped)";
    }
    std::cout << std::endl;
}

template <typename T>
void test_underflow()
{
    // START DO NOT CHANGE
    //  how many times will we iterate
    const unsigned long int steps = 5;
    // how much will we subtract each step (result should be: start - (increment * steps))
    const T decrement = std::numeric_limits<T>::max() / steps;
    // whats our starting point
    const T start = std::numeric_limits<T>::max();

    std::cout << "Underflow Test of Type = " << typeid(T).name() << std::endl;
    // END DO NOT CHANGE

    std::cout << "\tSubtracting Numbers Without Overflow (" << +start << ", "
              << +decrement << ", " << steps << ") = ";
    const NumericResult<T> safe_result = subtract_numbers<T>(start, decrement, steps);
    std::cout << "Underflow: " << std::boolalpha << safe_result.range_error
              << ", Result: " << +safe_result.value << std::endl;

    std::cout << "\tSubtracting Numbers With Overflow (" << +start << ", "
              << +decrement << ", " << (steps + 1) << ") = ";
    const NumericResult<T> underflow_result = subtract_numbers<T>(start, decrement, steps + 1);
    std::cout << "Underflow: " << std::boolalpha << underflow_result.range_error
              << ", Result: " << +underflow_result.value;
    if (underflow_result.range_error)
    {
        std::cout << " (last safe value; operation stopped)";
    }
    std::cout << std::endl;
}

void do_overflow_tests(const std::string& star_line)
{
    std::cout << std::endl << star_line << std::endl;
    std::cout << "*** Running Overflow Tests ***" << std::endl;
    std::cout << star_line << std::endl;

    // Signed integers
    test_overflow<char>();
    test_overflow<wchar_t>();
    test_overflow<short int>();
    test_overflow<int>();
    test_overflow<long>();
    test_overflow<long long>();

    // Unsigned integers
    test_overflow<unsigned char>();
    test_overflow<unsigned short int>();
    test_overflow<unsigned int>();
    test_overflow<unsigned long>();
    test_overflow<unsigned long long>();

    // Floating-point numbers
    test_overflow<float>();
    test_overflow<double>();
    test_overflow<long double>();
}

void do_underflow_tests(const std::string& star_line)
{
    std::cout << std::endl << star_line << std::endl;
    std::cout << "*** Running Underflow Tests ***" << std::endl;
    std::cout << star_line << std::endl;

    // Signed integers
    test_underflow<char>();
    test_underflow<wchar_t>();
    test_underflow<short int>();
    test_underflow<int>();
    test_underflow<long>();
    test_underflow<long long>();

    // Unsigned integers
    test_underflow<unsigned char>();
    test_underflow<unsigned short int>();
    test_underflow<unsigned int>();
    test_underflow<unsigned long>();
    test_underflow<unsigned long long>();

    // Floating-point numbers
    test_underflow<float>();
    test_underflow<double>();
    test_underflow<long double>();
}

/// <summary>Entry point into the application.</summary>
/// <returns>0 when complete</returns>
int main()
{
    const std::string star_line = std::string(50, '*');

    std::cout << "Starting Numeric Underflow / Overflow Tests!" << std::endl;

    do_overflow_tests(star_line);
    do_underflow_tests(star_line);

    std::cout << std::endl << "All Numeric Underflow / Overflow Tests Complete!" << std::endl;

    return 0;
}

// Run in Visual Studio: Ctrl + F5 or Debug > Start Without Debugging.
