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

    constexpr auto &operator[](this auto &&self, std::size_t row, std::size_t col)
    {
        return std::forward_like<decltype(self)>(self._m_data[row * self._m_cols + col]);
    }

    constexpr auto &operator[](this auto &&self, Point2D<std::size_t> pos)
    {
        return self[pos.x(), pos.y()];
    }

    constexpr auto &at(this auto &&self, std::size_t row, std::size_t col)
    {
        self.__check_bounds(row, col);
        return self[row, col];
    }

    constexpr auto &at(this auto &&self, Point2D<std::size_t> pos)
    {
        return self.at(pos.x(), pos.y());
    }

    /**
     * Executes `func` for each element in the matrix. It has three parameters:
     * 1. `item`: reference to the current item in the matrix (depending on const-ness of the
     * object it is called on, its type is either `T &` or `const T &`)
     * 2. `row`: `item`'s row position in the matrix (`std::size_t`)
     * 3. `column`: `item`'s column position in the matrix (`std::size_t`)
     */
    template <typename Self, typename Func>
    constexpr void for_each(this Self &&self, Func func)
        requires std::invocable<Func, decltype(self[0, 0]), const std::size_t &, const std::size_t &>
    {
        for (std::size_t i{0}; i < self.rows(); ++i)
            for (std::size_t j{0}; j < self.cols(); ++j)
                func(self[i, j], i, j);
    }

    /**
     * Counts occurences of `value`.
     */
    constexpr std::size_t count(const T &value) const
    {
        std::size_t result{0};
        for (std::size_t i{0}; i < size(); ++i)
            if (_m_data[i] == value)
                ++result;
        return result;
    }

    /**
     * Counts elements for which `pred` returns true. `pred` accepts three parameters:
     * 1. `item`: const reference to the current item in the matrix (`const T &`)
     * 2. `row`: `item`'s row position in the matrix (`std::size_t`)
     * 3. `column`: `item`'s column position in the matrix (`std::size_t`)
     */
    template <std::predicate<const T &, const std::size_t &, const std::size_t &> Pred>
    constexpr std::size_t count_if(Pred pred) const
    {
        std::size_t result{0};
        for (std::size_t i{0}; i < rows(); ++i)
            for (std::size_t j{0}; j < cols(); ++j)
                if (pred((*this)[i, j], i, j))
                    ++result;
        return result;
    }

    /**
     * Counts elements for which `pred` returns true. `pred` accepts one parameter:
     * 1. `item`: const reference to the current item in the matrix (`const T &`)
     */
    template <std::predicate<const T &> Pred>
    constexpr std::size_t count_if(Pred pred) const
    {
        std::size_t result{0};
        for (std::size_t i{0}; i < size(); ++i)
            if (pred(_m_data[i]))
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
