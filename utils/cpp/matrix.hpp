#ifndef __AOC_MATRIX_HPP__
#define __AOC_MATRIX_HPP__

#include "concepts.hpp"
#include "point.hpp"

#include <memory>
#include <stdexcept>
#include <utility>

template <numeric T>
class Matrix2D
{
public:
    using value_type = T;

    constexpr Matrix2D(std::size_t rows, std::size_t cols)
        : _m_rows{rows},
          _m_cols{cols},
          _m_data{_m_rows == 0 || _m_cols == 0 ? nullptr : std::make_unique<T[]>(_m_rows * _m_cols)}
    {
    }

    constexpr Matrix2D(const Matrix2D &other)
        : Matrix2D{other._m_rows, other._m_cols}
    {
        for (std::size_t i{0}; i < size(); ++i)
            _m_data[i] = other._m_data[i];
    }

    constexpr Matrix2D &operator=(const Matrix2D &other)
    {
        if (_m_rows != other._m_rows || _m_cols != other._m_cols)
        {
            _m_rows = other._m_rows;
            _m_cols = other._m_cols;
            _m_data = _m_rows == 0 || _m_cols == 0 ? nullptr : std::make_unique<T[]>(_m_rows * _m_cols);
        }
        for (std::size_t i{0}; i < size(); ++i)
            _m_data[i] = other._m_data[i];
        return *this;
    }

    constexpr Matrix2D(Matrix2D &&other) noexcept
        : _m_rows{std::exchange(other._m_rows, 0)},
          _m_cols{std::exchange(other._m_cols, 0)},
          _m_data{std::exchange(other._m_data, nullptr)}
    {
    }

    constexpr Matrix2D &operator=(Matrix2D &&other)
    {
        _m_rows = std::exchange(other._m_rows, 0);
        _m_cols = std::exchange(other._m_cols, 0);
        _m_data = std::exchange(other._m_data, nullptr);
        return *this;
    }

    constexpr ~Matrix2D() = default;

    constexpr T &operator[](std::size_t row, std::size_t col)
    {
        return _m_data[row * _m_cols + col];
    }

    constexpr const T &operator[](std::size_t row, std::size_t col) const
    {
        return _m_data[row * _m_cols + col];
    }

    constexpr T &operator[](Point2D<std::size_t> pos)
    {
        return (*this)[pos.x, pos.y];
    }

    constexpr const T &operator[](Point2D<std::size_t> pos) const
    {
        return (*this)[pos.x, pos.y];
    }

    constexpr T &at(std::size_t row, std::size_t col)
    {
        __check_bounds(row, col);
        return (*this)[row, col];
    }

    constexpr const T &at(std::size_t row, std::size_t col) const
    {
        __check_bounds(row, col);
        return (*this)[row, col];
    }

    constexpr T &at(Point2D<std::size_t> pos)
    {
        return at(pos.x, pos.y);
    }

    constexpr const T &at(Point2D<std::size_t> pos) const
    {
        return at(pos.x, pos.y);
    }

    constexpr std::size_t count(const T &value) const
    {
        std::size_t result{0};
        for (std::size_t i{0}; i < size(); ++i)
            if (_m_data[i] == value)
                ++result;
        return result;
    }

    constexpr std::size_t rows() const noexcept
    {
        return _m_rows;
    }

    constexpr std::size_t cols() const noexcept
    {
        return _m_cols;
    }

    constexpr std::size_t size() const noexcept
    {
        return _m_rows * _m_cols;
    }

private:
    constexpr void __check_bounds(std::size_t row, std::size_t col) const
    {
        if (row >= rows() || col >= cols())
            throw std::out_of_range{"Matrix2D out of range access"};
    }

    std::size_t _m_rows, _m_cols;
    std::unique_ptr<T[]> _m_data;
};

#endif // __AOC_MATRIX_HPP__
