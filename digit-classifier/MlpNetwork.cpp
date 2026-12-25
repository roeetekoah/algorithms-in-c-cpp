/**
 * @file MlpNetwork.cpp
 * @brief Implementation of the MlpNetwork class.
*/

#include "MlpNetwork.h"

MlpNetwork::MlpNetwork(Matrix weights[], Matrix biases[]) : _layers{
        Dense(weights[0], biases[0], activation::relu),
        Dense(weights[1], biases[1], activation::relu),
        Dense(weights[2], biases[2], activation::relu),
        Dense(weights[3], biases[3], activation::softmax)
}{};

digit MlpNetwork::operator()(const Matrix &x) const {
    Matrix result = _layers[0](x);

    for(int i = 1; i < MLP_SIZE; i++) {
        result = _layers[i](result);
    }

    const unsigned int winner = result.argmax();
    return {winner, result[static_cast<int>(winner)]};
}
