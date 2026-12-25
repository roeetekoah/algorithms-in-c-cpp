/**
 * @file Activation.h
 * @brief Definition of activation functions for matrices.
 */

#ifndef ACTIVATION_H
#define ACTIVATION_H

#include "Matrix.h"

namespace activation {

    /**
     * @typedef ActivationFunction
     * @brief Typedef for an activation function that takes a Matrix and
     * returns a Matrix.
     */
    typedef Matrix (*ActivationFunction)(const Matrix&);

    /**
     * @brief Applies the ReLU activation function to the input matrix.
     * @param x Input matrix.
     * @return Matrix with ReLU applied element-wise.
     */
    Matrix relu(const Matrix& x);

    /**
     * @brief Calculates the softmax coefficient for a given matrix.
     * @param x Input matrix.
     * @param m_size Number of elements in the matrix.
     * @return Softmax coefficient.
     */
    float softmax_coe(const Matrix& x, int m_size);

    /**
     * @brief Applies the softmax activation function to the input matrix.
     * @param x Input matrix.
     * @return Matrix with softmax applied element-wise.
     */
    Matrix softmax(const Matrix& x);

}

#endif //ACTIVATION_H
