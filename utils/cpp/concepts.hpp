#ifndef __AOC_CONCEPTS_HPP__
#define __AOC_CONCEPTS_HPP__

#include <concepts>

template <typename T>
constexpr bool is_numeric_v = false;

template <std::integral T>
constexpr bool is_numeric_v<T> = true;

template <std::floating_point T>
constexpr bool is_numeric_v<T> = true;

template <typename T>
concept numeric = is_numeric_v<T>;

#endif // __AOC_CONCEPTS_HPP__
