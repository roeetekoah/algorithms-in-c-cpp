/**
 * @file Matrix.h
 * @brief Definition of the Matrix class
 */

#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <cstring>
#include <cmath>
#include <limits>

#define MATRIX_INDEX(cols, i, j) (((i) * (cols)) + (j))
#define PIXEL_THRESHOLD 0.1

/**
 * @struct matrix_dims
 * @brief A structure to hold matrix dimensions.
 */
struct matrix_dims {
    int rows; ///< Number of rows
    int cols; ///< Number of columns
};

/**
 * @class Matrix
 * @brief A class representing a matrix with dynamic dimensions.
 */
class Matrix {
public:
    /**
     * @brief Constructs a matrix with specified rows and columns.
     * @param rows Number of rows.
     * @param cols Number of columns.
     */
    Matrix(int rows, int cols);

    /**
     * @brief Default constructor that initializes a 1x1 matrix.
     */
    Matrix();

    /**
     * @brief Copy constructor.
     * @param m Matrix to copy.
     */
    Matrix(const Matrix& m);

    /**
     * @brief Destructor.
     */
    ~Matrix();

    /**
     * @brief Get the number of rows in the matrix.
     * @return Number of rows.
     */
    int get_rows() const;

    /**
     * @brief Get the number of columns in the matrix.
     * @return Number of columns.
     */
    int get_cols() const;

    /**
     * @brief Transpose the matrix.
     * @return Reference to the transposed matrix.
     */
    Matrix& transpose();

    /**
     * @brief Vectorize the matrix.
     * @return Reference to the vectorized matrix.
     */
    Matrix& vectorize();

    /**
     * @brief Print the matrix.
     */
    void plain_print() const;

    /**
     * @brief Perform element-wise multiplication (Hadamard product).
     * @param other The matrix to multiply with.
     * @return The resulting matrix.
     */
    Matrix dot(const Matrix& other) const;

    /**
     * @brief Calculate the Frobenius norm of the matrix.
     * @return The Frobenius norm.
     */
    float norm() const;

    /**
     * @brief Compute the reduced row echelon form (RREF) of the matrix.
     * @return The RREF matrix.
     */
    Matrix rref() const;

    /**
     * @brief Find the index of the maximum element.
     * @return The index of the maximum element.
     */
    unsigned int argmax() const;

    /**
     * @brief Calculate the sum of all elements in the matrix.
     * @return The sum of all elements.
     */
    float sum() const;

    /**
     * @brief Resize the matrix.
     * @param new_rows New number of rows.
     * @param new_cols New number of columns.
     */
    void resize(int new_rows, int new_cols);

    /**
     * @brief Add another matrix to this matrix.
     * @param other The matrix to add.
     * @return Reference to this matrix after addition.
     */
    Matrix& operator+=(const Matrix& other);

    /**
     * @brief Add two matrices.
     * @param other The matrix to add.
     * @return The resulting matrix.
     */
    Matrix operator+(const Matrix& other);

    /**
     * @brief Assign another matrix to this matrix.
     * @param other The matrix to assign.
     * @return Reference to this matrix after assignment.
     */
    Matrix& operator=(const Matrix& other);

    /**
     * @brief Multiply the matrix by another matrix.
     * @param other The matrix to multiply with.
     * @return The resulting matrix.
     */
    Matrix operator*(const Matrix& other) const;

    /**
     * @brief Multiply the matrix by a scalar.
     * @param scalar The scalar to multiply with.
     * @return The resulting matrix.
     */
    Matrix operator*(float scalar) const;

    /**
     * @brief Friend function to multiply a scalar by a matrix.
     * @param scalar The scalar to multiply with.
     * @param m The matrix to multiply.
     * @return The resulting matrix.
     */
    friend Matrix operator*(float scalar, const Matrix& m);

    /**
     * @brief Access element by (row, col) for read-only.
     * @param row Row index.
     * @param col Column index.
     * @return Value of the element at (row, col).
     */
    float operator()(int row, int col) const;

    /**
     * @brief Access element by single index for read-only.
     * @param ind Index in the array.
     * @return Value of the element at the given index.
     */
    float operator[](int ind) const;

    /**
     * @brief Access element by (row, col) for assignment.
     * @param row Row index.
     * @param col Column index.
     * @return Reference to the element at (row, col).
     */
    float& operator()(int row, int col);

    /**
     * @brief Access element by single index for assignment.
     * @param ind Index in the array.
     * @return Reference to the element at the given index.
     */
    float& operator[](int ind);

    /**
     * @brief Print the matrix to an output stream.
     * @param os Output stream.
     * @param m Matrix to print.
     * @return The output stream.
     */
    friend std::ostream& operator<<(std::ostream &os, const Matrix& m);

    /**
     * @brief Read the matrix from an input stream.
     * @param is Input stream.
     * @param m Matrix to read into.
     * @return The input stream.
     */
    friend std::istream& operator>>(std::istream &is, Matrix& m);

private:
    int _rows; ///< Number of rows
    int _cols; ///< Number of columns
    float *_data; ///< Pointer to matrix _data

    /**
     * @brief Get the size of the matrix (number of elements).
     * @return Size of the matrix.
     */
    size_t get_size() const;
};

#endif //MATRIX_H
