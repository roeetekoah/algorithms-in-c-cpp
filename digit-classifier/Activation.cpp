/**
 * @file Activation.cpp
 * @brief Implementation of activation functions for matrices.
 */

#include "Activation.h"

Matrix activation::relu(const Matrix& x) {
    Matrix result(x);

    int matrix_size = x.get_cols() * x.get_rows();
    for (int i = 0; i < matrix_size; i++) {
        if(result[i] >= 0) {
            continue;
        }

        result[i] = 0;
    }

    return result;
}

float activation::softmax_coe(const Matrix& x, int matrix_size) {
    float exp_sum = 0;
    for(int i = 0; i < matrix_size; i++) {
        exp_sum += std::exp(x[i]);
    }

    return 1/exp_sum;
}

Matrix activation::softmax(const Matrix& x) {
    Matrix result(x.get_rows(), x.get_cols());

    int matrix_size = x.get_cols() * x.get_rows();
    // Subtracting a common offset leaves the probabilities unchanged.
    const float maximum = x[static_cast<int>(x.argmax())];
    for (int i = 0; i < matrix_size; ++i) {
        result[i] = x[i] - maximum;
    }
    float softmax_coefficient = softmax_coe(result, matrix_size);

    for(int i = 0; i < matrix_size; i++) {
        result[i] = softmax_coefficient * std::exp(result[i]);
    }

    return result;
}
