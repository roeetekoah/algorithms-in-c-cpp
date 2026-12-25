#include "MlpNetwork.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
// Segments are numbered clockwise from the top with the middle bar last.
constexpr int masks[] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f};
constexpr int rows[] = {3, 8, 19, 24, 19, 8, 14};
constexpr int cols[] = {14, 21, 21, 14, 6, 6, 14};

Matrix display(int mask) {
    Matrix input(28, 28);
    for (int s = 0; s < 7; ++s) {
        if (!(mask & (1 << s))) continue;
        const bool horizontal = s == 0 || s == 3 || s == 6;
        for (int i = -4; i <= 4; ++i) {
            input(rows[s] + (horizontal ? 0 : i), cols[s] + (horizontal ? i : 0)) = 1;
        }
    }
    input.vectorize();
    return input;
}

void display_weights(Matrix *w, Matrix *b) {
    // The hidden layers pass on the seven segment centers. Each output
    // logit is -4 times the Hamming distance to one digit's pattern.
    for (int s = 0; s < 7; ++s) {
        w[0](s, 28 * rows[s] + cols[s]) = 1;
        w[1](s, s) = w[2](s, s) = 1;
        for (int d = 0; d < 10; ++d) {
            const bool on = (masks[d] & (1 << s)) != 0;
            w[3](d, s) = on ? 4 : -4;
            if (on) b[3][d] -= 4;
        }
    }
}

void load(const char *name, Matrix &target) {
    std::ifstream input(name, std::ios::binary);
    if (!input) throw std::runtime_error(std::string("Cannot open ") + name);
    input >> target;
    if (input.peek() != std::char_traits<char>::eof()) {
        throw std::runtime_error(std::string("Extra data in ") + name);
    }
}
}

int main(int argc, char **argv) try {
    if (argc != 1 && argc != 10) {
        std::cerr << "Usage: digits [IMAGE W1 B1 W2 B2 W3 B3 W4 B4]\n";
        return 1;
    }

    Matrix w[MLP_SIZE], b[MLP_SIZE];
    for (int i = 0; i < MLP_SIZE; ++i) {
        w[i] = Matrix(weights_dims[i].rows, weights_dims[i].cols);
        b[i] = Matrix(bias_dims[i].rows, bias_dims[i].cols);
        if (argc == 10) {
            load(argv[2 + 2 * i], w[i]);
            load(argv[3 + 2 * i], b[i]);
        }
    }
    if (argc == 1) display_weights(w, b);
    const MlpNetwork network(w, b);
    if (argc == 10) {
        Matrix image(784, 1);
        load(argv[1], image);
        const digit result = network(image);
        std::cout << result.value << " " << result.probability << '\n';
        return 0;
    }

    for (unsigned int d = 0; d < 10; ++d) {
        const digit result = network(display(masks[d]));
        std::cout << "Display " << d << ", prediction " << result.value
                  << ", probability " << result.probability << '\n';
        if (result.value != d || !(result.probability > 0.9f)) return 1;
    }
    return 0;
} catch (const std::exception &err) {
    std::cerr << err.what() << '\n';
    return 1;
}
