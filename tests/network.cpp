#include "MlpNetwork.h"
#include <cmath>
#include <iostream>

int main() {
    Matrix x(2, 1);
    x[0] = 1000;
    x[1] = 1001;
    const Matrix probabilities = activation::softmax(x);
    if (!(std::abs(probabilities[1] - 0.7310586f) < 1e-5f) ||
        !(std::abs(probabilities[0] + probabilities[1] - 1) < 1e-5f)) {
        std::cerr << "Softmax failed on large logits\n";
        return 1;
    }

    Matrix w(2, 2), b(2, 1);
    w(0, 0) = 2;
    w(1, 1) = -2;
    b[0] = 3;
    const Dense layer(w, b, activation::relu);
    w(0, 0) = 0;
    const Matrix y = layer(x);
    if (y[0] != 2003 || y[1] != 0) {
        std::cerr << "Dense layer failed\n";
        return 1;
    }
    return 0;
}
