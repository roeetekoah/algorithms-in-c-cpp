# Algorithms in C and C++

A generic Markov chain in C and a digit classifier in C++. Both use only the standard libraries.

## Build and run

Use CMake 3.16 or newer, Ninja, and compilers for C11 and C++17.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/words 7 3 markov-chain/kites.txt
./build/board 11 2
./build/digits
```

## [Markov chain](markov-chain)

I used the same [transition engine](markov-chain/markov_chain.c) for two different kinds of state. Callbacks tell it how to copy, compare, print and free each state and when to stop. Repeated transitions increase the weight of an existing edge.

- [Text generation](markov-chain/tweets_generator.c) learns which words follow each other. `words SEED COUNT FILE [WORD_LIMIT]` starts at a random nonterminal word and stops at a period or 20 words. The optional limit controls how much of the corpus to read. Use plain text with up to 998 bytes per line.
- [Snakes and ladders](markov-chain/snakes_and_ladders.c) represents each square as a state. Die rolls give the possible moves, while a snake or ladder forces a single transition. `board SEED COUNT` starts each walk at square 1 and stops at square 100 or after 60 visited squares.

## [Digit classifier](digit-classifier)

I implemented [matrix operations](digit-classifier/Matrix.cpp), [dense layers](digit-classifier/Dense.cpp) and the [forward pass](digit-classifier/MlpNetwork.cpp) for a 28 × 28 grayscale image. Three ReLU layers of widths 128, 64 and 20 feed a ten-way softmax.

Running `digits` exercises the full network with ten generated seven-segment displays. The example weights read the center of each segment and score each digit by the number of mismatches. This checks inference on known inputs. It gives no estimate of accuracy on handwriting.

To run a trained model, supply the image and parameters as headerless row-major arrays of native 32-bit floats.

```sh
./build/digits IMAGE W1 B1 W2 B2 W3 B3 W4 B4
```

The image has 784 values. Weight shapes are 128 × 784, 64 × 128, 20 × 64 and 10 × 20. Each bias vector has one entry per output row. The program prints the predicted digit and its softmax probability.

## Source and tests

I adapted my coursework implementations for standalone builds. The drivers, board setup, sample data and example weights replace course materials. The [tests](tests) cover weighted transitions, terminal states, matrix operations, activation functions and all three executables.

For systems work, see [memory latency](https://github.com/roeetekoah/operating-systems/tree/main/memory-latency) and [virtual memory](https://github.com/roeetekoah/operating-systems/tree/main/virtual-memory).
