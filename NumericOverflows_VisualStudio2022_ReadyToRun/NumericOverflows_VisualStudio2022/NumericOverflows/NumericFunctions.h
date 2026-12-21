#pragma once

#include <cmath>        // std::isfinite for floating-point input validation
#include <limits>       // std::numeric_limits<T>::lowest() and max()
#include <type_traits>  // std::is_arithmetic_v, std::is_floating_point_v

// Return the last safely representable value and a status flag.
// range_error == true means the complete operation could not be performed.
// The caller must not treat value as the final mathematical answer in that case.
template <typename T>
struct NumericResult
{
    T value;
    bool range_error;
};

/// <summary>
/// Safely compute start + (increment * steps), checking every addition.
/// Supports the integral and floating-point types used in the assignment.
/// </summary>
template <typename T>
NumericResult<T> add_numbers(T const& start, T const& increment,
                             unsigned long int const& steps)
{
    static_assert(std::is_arithmetic_v<T> && !std::is_same_v<T, bool>,
                  "add_numbers requires a numeric type other than bool");

    const T maximum = std::numeric_limits<T>::max();
    // lowest() is the most negative finite floating-point value; min() is NOT.
    const T minimum = std::numeric_limits<T>::lowest();
    T result = start;

    // Reject NaN and infinities rather than letting an invalid input propagate.
    if constexpr (std::is_floating_point_v<T>)
    {
        if (!std::isfinite(start) || !std::isfinite(increment))
        {
            return { result, true };
        }
    }

    for (unsigned long int i = 0; i < steps; ++i)
    {
        // Check BEFORE adding. The comparisons are arranged to keep each
        // bound calculation representable, even for signed integer limits.
        if ((increment > T{0} && result > maximum - increment) ||
            (increment < T{0} && result < minimum - increment))
        {
            return { result, true }; // Stop before overflow/under-range.
        }

        result += increment; // Safe: the next value is within [lowest, max].
    }

    return { result, false }; // All steps completed successfully.
}

/// <summary>
/// Safely compute start - (decrement * steps), checking every subtraction.
/// </summary>
template <typename T>
NumericResult<T> subtract_numbers(T const& start, T const& decrement,
                                  unsigned long int const& steps)
{
    static_assert(std::is_arithmetic_v<T> && !std::is_same_v<T, bool>,
                  "subtract_numbers requires a numeric type other than bool");

    const T maximum = std::numeric_limits<T>::max();
    const T minimum = std::numeric_limits<T>::lowest();
    T result = start;

    if constexpr (std::is_floating_point_v<T>)
    {
        if (!std::isfinite(start) || !std::isfinite(decrement))
        {
            return { result, true };
        }
    }

    for (unsigned long int i = 0; i < steps; ++i)
    {
        // A positive decrement can cross lowest(); a negative decrement
        // makes subtraction into addition and can cross max().
        // These checks also prevent unsigned integer wraparound.
        if ((decrement > T{0} && result < minimum + decrement) ||
            (decrement < T{0} && result > maximum + decrement))
        {
            return { result, true }; // Do not perform an unsafe step.
        }

        result -= decrement; // Safe after the bounds check.
    }

    return { result, false };
}
