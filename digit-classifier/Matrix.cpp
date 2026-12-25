/**
 * @file Matrix.cpp
 * @brief Implementation of the Matrix class
*/

#include <algorithm>
#include <stdexcept>
#include "Matrix.h"

Matrix::Matrix(int rows, int cols) : _rows(rows), _cols(cols) {
    if(rows <= 0 || cols <= 0 || rows > std::numeric_limits<int>::max() / cols) {
        throw std::invalid_argument("Invalid matrix dimensions");
    }

    this->_data = new float[rows * cols];
    std::memset(_data, 0, rows * cols * sizeof(*_data));
}

Matrix::Matrix() : Matrix(1, 1) {};

Matrix::Matrix(const Matrix& m) : Matrix(m._rows, m._cols){
    for(int i = 0; i < _rows * _cols; i++) {
        (*this)[i] = m[i];
    }
}

Matrix::~Matrix() {
    delete[] _data;
}

int Matrix::get_rows() const {
    return _rows;
}

int Matrix::get_cols() const {
    return _cols;
}

size_t Matrix::get_size() const {
    return _rows * _cols;
}

Matrix& Matrix::transpose() {
    auto *transposed_data = new float[_rows * _cols];
    for(int i = 0; i < _rows; i++) {
        for(int j = 0; j < _cols; j++) {
            transposed_data[(j * _rows) + i] = (*this)(i, j);
        }
    }

    delete[] _data;
    _data = transposed_data;
    std::swap(_rows, _cols);

    return *this;
}

Matrix& Matrix::vectorize() {
    _rows = _rows * _cols;
    _cols = 1;
    return *this;
}

void Matrix::plain_print() const {
    for (int i = 0; i < _rows; ++i) {
        for (int j = 0; j < _cols; ++j) {
            std::cout << (*this)(i, j) << ' ';
        }
        std::cout << '\n';
    }
}

Matrix Matrix::dot(const Matrix& other) const {
    if(_rows != other._rows || _cols != other._cols) {
        throw std::invalid_argument("Matrices dimensions must match");
    }

    Matrix dotted_m (_rows, _cols);

    for(int i = 0; i < _rows; i++) {
        for(int j = 0; j < _cols; j++) {
            dotted_m(i, j) = (*this)(i, j) *
                    other(i, j);
        }
    }

    return dotted_m;
}

float Matrix::norm() const {
    float norm_val = 0;
    for(int i = 0; i < _rows; i++) {
        for(int j = 0; j < _cols; j++) {
            norm_val += powf((*this)(i, j), 2);
        }
    }

    return sqrtf(norm_val);
}

Matrix Matrix::rref() const {
    Matrix result(*this);
    int lead = 0;
    for (int r = 0; r < _rows; ++r) {
        if (_cols <= lead) {
            break;
        }
        int i = r;
        while (result(i, lead) == 0) {
            ++i;
            if (i == _rows) {
                i = r;
                ++lead;
                if (_cols == lead) {
                    break;
                }
            }
        }
        if (_cols == lead) {
            break;
        }
        for (int j = 0; j < _cols; ++j) {
            std::swap(result(r, j), result(i, j));
        }
        float div = result(r, lead);
        for (int j = 0; j < _cols; ++j) {
            result(r, j) /= div;
        }
        for (int i = 0; i < _rows; ++i) {
            if (i != r) {
                float sub = result(i, lead);
                for (int j = 0; j < _cols; ++j) {
                    result(i, j) -= sub * result(r, j);
                }
            }
        }
        ++lead;
    }
    return result;
}

unsigned int Matrix::argmax() const {
    int argmax = 0;
    for(int i = 1; i < (int)get_size(); i++) {
        if ((*this)[i] <= (*this)[argmax]) {
            continue;
        }

        argmax = i;
    }

    return (unsigned int)argmax;
}

float Matrix::sum() const {
    float result = 0;
    for(int i = 0; i < _rows; i++) {
        for (int j = 0; j < _cols; j++) {
            result += (*this)(i, j);
        }
    }

    return result;
}

Matrix& Matrix::operator+=(const Matrix &other) {
    if(_rows != other._rows || _cols != other._cols) {
        throw std::invalid_argument("Matrices dimensions must match");
    }

    for(int i = 0; i < _rows; i++) {
        for (int j = 0; j < _cols; j++) {
            (*this)(i, j) += other(i, j);
        }
    }

    return *this;
}

Matrix Matrix::operator+(const Matrix &other) {
    Matrix result(*this);
    result += other;
    return result;
}

void Matrix::resize(int new_rows, int new_cols) {
    if (new_rows <= 0 || new_cols <= 0 ||
        new_rows > std::numeric_limits<int>::max() / new_cols) {
        throw std::invalid_argument("Invalid matrix dimensions");
    }
    auto *new_data = new float[new_rows * new_cols];

    std::memset(new_data, 0,
                new_rows * new_cols * sizeof(*_data));
    std::copy_n(_data, std::min(new_rows * new_cols, _rows * _cols),
                new_data);

    delete[] _data;

    _data = new_data;
    _rows = new_rows;
    _cols = new_cols;
}

Matrix& Matrix::operator=(const Matrix &other) {
    if(&other == this) {
        return *this;
    }

    if(_rows != other._rows || _cols != other._cols) {
        resize(other._rows, other._cols);
    }

    for(int i = 0; i < _rows; i++) {
        for (int j = 0; j < _cols; j++) {
            (*this)(i, j) = other(i, j);
        }
    }

    return *this;
}

Matrix Matrix::operator*(float scalar) const {
    Matrix result(*this);

    for(int i = 0; i < _rows; i++) {
        for (int j = 0; j < _cols; j++) {
            result(i, j) *= scalar;
        }
    }

    return result;
}

Matrix Matrix::operator*(const Matrix &other) const {
    if (_cols != other._rows) {
        throw std::invalid_argument("Matrices dimensions do not "
                                    "allow multiplication");
    }

    Matrix result(_rows, other._cols);
    for (int i = 0; i < _rows; ++i) {
        for (int j = 0; j < other._cols; ++j) {
            result(i, j) = 0;
            for (int k = 0; k < _cols; ++k) {
                result(i, j) +=
                        (*this)(i, k) * other(k, j);
            }
        }
    }
    return result;
}

Matrix operator*(float scalar, const Matrix& m) {
    return m * scalar;
}

float Matrix::operator()(int row, int col) const {
    if (row < 0 || row >= _rows || col < 0 || col >= _cols) {
        throw std::out_of_range("Index out of range");
    }
    return _data[MATRIX_INDEX(_cols, row, col)];
}

float Matrix::operator[](int ind) const {
    if (ind < 0 || ind >= _rows * _cols) {
        throw std::out_of_range("Index out of range");
    }
    return _data[ind];
}

float& Matrix::operator()(int row, int col) {
    if (row < 0 || row >= _rows || col < 0 || col >= _cols) {
        throw std::out_of_range("Index out of range");
    }

    return _data[MATRIX_INDEX(_cols, row, col)];
}

float& Matrix::operator[](int ind) {
    if (ind < 0 || ind >= _rows * _cols) {
        throw std::out_of_range("Index out of range");
    }

    return _data[ind];
}

std::ostream& operator<<(std::ostream &os, const Matrix& m) {
    for (int i = 0; i < m.get_rows(); i++) {
        for (int j = 0; j < m.get_cols(); j++) {
            if (m(i, j) > PIXEL_THRESHOLD) {
                os << "**";
            } else {
                os << "  ";
            }
        }
        os << '\n';
    }

    return os;
}

std::istream& operator>>(std::istream &is, Matrix& m) {
    for (int i = 0; i < (int)m.get_size(); i++) {
        is.read((char *)&m._data[i], sizeof(float));
        if(!is.good()) {
            throw std::runtime_error("Insufficient _data to "
                                     "fill the matrix");
        }
    }

    return is;
}
