#ifndef __AOC_CONCEPTS_HPP__
#define __AOC_CONCEPTS_HPP__

#include <concepts>

template <typename T>
concept numeric = std::integral<T> || std::floating_point<T>;

#endif // __AOC_CONCEPTS_HPP__
