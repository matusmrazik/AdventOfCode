#ifndef __AOC_VECTOR_HPP__
#define __AOC_VECTOR_HPP__

#include "concepts.hpp"

#include <memory>
#include <stdexcept>
#include <utility>

template <numeric T>
class Vector
{
public:
    using value_type = T;

    constexpr Vector() noexcept
        : _m_size{0},
          _m_data{nullptr}
    {
    }

    constexpr Vector(std::size_t n)
        : _m_size{n},
          _m_data{_m_size == 0 ? nullptr : std::make_unique<T[]>(_m_size)}
    {
    }

    template <numeric U, std::size_t N>
    constexpr Vector(const U (&arr)[N])
        : _m_size{N},
          _m_data{_m_size == 0 ? nullptr : std::make_unique<T[]>(_m_size)}
    {
        for (std::size_t i{0}; i < size(); ++i)
            _m_data[i] = static_cast<T>(arr[i]);
    }

    constexpr Vector(const Vector &other)
        : Vector{other._m_size}
    {
        for (std::size_t i{0}; i < size(); ++i)
            _m_data[i] = other._m_data[i];
    }

    constexpr Vector &operator=(const Vector &other)
    {
        if (_m_size != other._m_size)
        {
            _m_size = other._m_size;
            _m_data = _m_size == 0 ? nullptr : std::make_unique<T[]>(_m_size);
        }
        for (std::size_t i{0}; i < size(); ++i)
            _m_data[i] = other._m_data[i];
        return *this;
    }

    constexpr Vector(Vector &&other) noexcept
        : _m_size{std::exchange(other._m_size, 0)},
          _m_data{std::exchange(other._m_data, nullptr)}
    {
    }

    constexpr Vector &operator=(Vector &&other)
    {
        _m_size = std::exchange(other._m_size, 0);
        _m_data = std::exchange(other._m_data, nullptr);
        return *this;
    }

    constexpr ~Vector() = default;

    constexpr auto &operator[](this auto &&self, std::size_t pos)
    {
        return std::forward_like<decltype(self)>(self._m_data[pos]);
    }

    constexpr auto &at(this auto &&self, std::size_t pos)
    {
        self.__check_bounds(pos);
        return self[pos];
    }

    constexpr std::size_t size() const noexcept
    {
        return _m_size;
    }

private:
    constexpr void __check_bounds(std::size_t pos) const
    {
        if (pos >= size())
            throw std::out_of_range{"Vector out of range access"};
    }

    std::size_t _m_size;
    std::unique_ptr<T[]> _m_data;
};

#endif // __AOC_VECTOR_HPP__
