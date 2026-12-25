/**
 * @file Dense.cpp
 * @brief Implementation of the Dense class.
 */

#include "Dense.h"

Dense::Dense(const Matrix &weights, const Matrix &bias,
             activation::ActivationFunction act_func) : _weights(weights),
                                                        _bias(bias),
                                                        _act_func(act_func) {};

const Matrix& Dense::get_weights() const {
    return _weights;
}

const Matrix& Dense::get_bias() const {
    return _bias;
}

activation::ActivationFunction Dense::get_activation() const {
    return _act_func;
}

Matrix Dense::operator()(const Matrix &x) const {
    Matrix result;

    result = get_weights() * x;
    result += get_bias();

    return get_activation()(result);
}
