/**
 * @file Dense.h
 * @brief Definition of the Dense class.
 */

#ifndef DENSE_H
#define DENSE_H

#include "Activation.h"

/**
 * @class Dense
 * @brief A class representing a dense (fully connected) layer in a neural
 * network.
 */
class Dense {
public:
    /**
     * @brief Constructs a dense layer with given weights, bias, and
     * activation function.
     * @param weights Matrix representing the weights.
     * @param bias Matrix representing the bias.
     * @param act_func Activation function to be used.
     */
    Dense(const Matrix& weights, const Matrix& bias,
          activation::ActivationFunction act_func);

    /**
     * @brief Get the weights matrix.
     * @return Reference to the weights matrix.
     */
    const Matrix& get_weights() const;

    /**
     * @brief Get the bias matrix.
     * @return Reference to the bias matrix.
     */
    const Matrix& get_bias() const;

    /**
     * @brief Get the activation function.
     * @return Activation function.
     */
    activation::ActivationFunction get_activation() const;

    /**
     * @brief Applies the dense layer to an input matrix.
     * @param x Input matrix.
     * @return Output matrix after applying weights, bias, and activation
     * function.
     */
    Matrix operator()(const Matrix& x) const;

private:
    const Matrix _weights; ///< Weights matrix
    const Matrix _bias; ///< Bias matrix
    const activation::ActivationFunction _act_func; ///< Activation function
};

#endif //DENSE_H
