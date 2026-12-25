/**
 * @file MlpNetwork.h
 * @brief Definition of the MlpNetwork class.
 */

#ifndef MLPNETWORK_H
#define MLPNETWORK_H

#include "Dense.h"

#define MLP_SIZE 4

/**
 * @struct digit
 * @brief Identified (by Mlp network) digit with
 *        the associated probability.
 * @var value - Identified digit value
 * @var probability - identification probability
 */
typedef struct digit {
    unsigned int value; ///< Identified digit value
    float probability; ///< Identification probability
} digit;

const matrix_dims img_dims = {28, 28}; ///< Image dimensions

///< Weights dimensions for each layer
const matrix_dims weights_dims[] = {{128, 784},
                                    {64,  128},
                                    {20,  64},
                                    {10,  20}};

///< Bias dimensions for each layer
const matrix_dims bias_dims[] = {{128, 1},
                                 {64,  1},
                                 {20,  1},
                                 {10,  1}};

/**
 * @class MlpNetwork
 * @brief A class representing a Multi-Layer Perceptron (MLP) network.
 */
class MlpNetwork {
public:
    /**
     * @brief Constructs an MLP network with given weights and biases.
     * @param weights Array of matrices representing the weights for
     * each layer.
     * @param biases Array of matrices representing the biases for
     * each layer.
     */
    MlpNetwork(Matrix weights[MLP_SIZE], Matrix biases[MLP_SIZE]);

    /**
     * @brief Applies the MLP network to an input matrix.
     * @param x Input matrix.
     * @return Identified digit with probability.
     */
    digit operator()(const Matrix& x) const;

private:
    Dense _layers[MLP_SIZE]; ///< Array of dense layers
};

#endif // MLPNETWORK_H
