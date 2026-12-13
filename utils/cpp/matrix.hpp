#ifndef __AOC_MATRIX_HPP__
#define __AOC_MATRIX_HPP__

#include "concepts.hpp"

#include <stdexcept>

template <numeric T>
class Matrix2D
{
public:
    using value_type = T;

    Matrix2D(std::size_t rows, std::size_t cols)
        : _m_rows{rows}, _m_cols{cols}, _m_data{rows * cols == 0 ? nullptr : new T[rows * cols]{}}
    {
    }

    Matrix2D(const Matrix2D &other) = delete;
    Matrix2D &operator=(const Matrix2D &other) = delete;

    Matrix2D(Matrix2D &&other) = delete;
    Matrix2D &operator=(Matrix2D &&other) = delete;

    ~Matrix2D()
    {
        if (_m_data != nullptr)
            delete[] _m_data;
    }

    T &operator[](const std::size_t &row, const std::size_t &col)
    {
        return _m_data[row * _m_cols + col];
    }

    T operator[](const std::size_t &row, const std::size_t &col) const
    {
        return _m_data[row * _m_cols + col];
    }

    T &at(const std::size_t &row, const std::size_t &col)
    {
        __check_bounds(row, col);
        return (*this)[row, col];
    }

    T at(const std::size_t &row, const std::size_t &col) const
    {
        __check_bounds(row, col);
        return (*this)[row, col];
    }

    std::size_t rows() const
    {
        return _m_rows;
    }

    std::size_t cols() const
    {
        return _m_cols;
    }

    std::size_t size() const
    {
        return _m_rows * _m_cols;
    }

private:
    void __check_bounds(const std::size_t &row, const std::size_t &col) const
    {
        if (row >= rows() || col >= cols())
            throw std::out_of_range{"Matrix2D out of range access"};
    }

    std::size_t _m_rows, _m_cols;
    T *_m_data;
};

#endif // __AOC_MATRIX_HPP__
