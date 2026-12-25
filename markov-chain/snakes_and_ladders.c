#include "markov_chain.h"
#include "args.h"

enum { ENDING_POINT = 100, MAX_GAME_LEN = 60, DICE_MAX = 6 };

typedef struct {
    int number;
    int ladder_to;
    int snake_to;
} Cell;

static bool is_last_cell(const void *state) {
    const Cell *cell = state;
    return cell->number == ENDING_POINT;
}

static void *copy_cell(const void *src) {
    Cell *cell = malloc(sizeof(Cell));
    if (cell) *cell = *(const Cell *)src;
    return cell;
}

static void print_cell(const void *state) {
    const Cell *cell = state;
    printf("[%d]", cell->number);
    if (cell->snake_to) printf(" -snake to-> ");
    else if (cell->ladder_to) printf(" -ladder to-> ");
    else if (!is_last_cell(cell)) printf(" -> ");
}

static int comp_cell(const void *a, const void *b) {
    const Cell *cell1 = a, *cell2 = b;
    return cell1->number - cell2->number;
}

// Index by the number printed on the square. Zero denotes no jump.
static bool create_board(MarkovChain *chain) {
    const int jumps[ENDING_POINT + 1] = {
        [3]=28, [6]=18, [17]=9, [21]=44, [25]=7, [29]=54,
        [39]=19, [43]=74, [49]=26, [56]=86, [64]=47, [68]=92,
        [72]=32, [78]=95, [84]=62, [94]=59, [98]=87
    };
    MarkovNode *squares[ENDING_POINT + 1];
    for (int index = 1; index <= ENDING_POINT; ++index) {
        Cell cell = {index, 0, 0};
        if (jumps[index] > index) cell.ladder_to = jumps[index];
        else cell.snake_to = jumps[index];
        Node *node = add_to_database(chain, &cell);
        if (!node) return false;
        squares[index] = node->data;
    }
    for (int index = 1; index < ENDING_POINT; ++index) {
        if (jumps[index]) {
            if (add_node_to_frequency_list(squares[index], squares[jumps[index]], chain))
                return false;
        } else {
            for (int roll = 1; roll <= DICE_MAX && index + roll <= ENDING_POINT; ++roll) {
                if (add_node_to_frequency_list(squares[index], squares[index + roll], chain))
                    return false;
            }
        }
    }
    return true;
}

int main(int argc, char **argv) {
    int seed, count;
    if (argc != 3 || !number(argv[1], &seed, 0) || !number(argv[2], &count, 1)) {
        fprintf(stderr, "Usage: board SEED COUNT\n");
        return EXIT_FAILURE;
    }
    MarkovChain *chain;
    if (!initialize_markov_chain(&chain)) return EXIT_FAILURE;
    chain->copy_func = copy_cell;
    chain->comp_func = comp_cell;
    chain->is_last = is_last_cell;
    chain->free_data = free;
    chain->print_func = print_cell;
    if (!create_board(chain)) {
        free_markov_chain(&chain);
        return EXIT_FAILURE;
    }
    srand((unsigned int)seed);
    for (int i = 0; i < count; ++i) {
        printf("Walk %d: ", i + 1);
        generate_random_sequence(chain, chain->database->first->data, MAX_GAME_LEN);
        putchar('\n');
    }
    free_markov_chain(&chain);
    return EXIT_SUCCESS;
}
