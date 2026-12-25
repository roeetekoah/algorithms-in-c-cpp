#include "markov_chain.h"
#include <string.h>

static void *duplicate(const void *s) {
    size_t len = strlen(s) + 1;
    char *copy = malloc(len);
    return copy ? memcpy(copy, s, len) : NULL;
}

static int compare(const void *a, const void *b) {
    return strcmp(a, b);
}

static bool terminal(const void *s) {
    return strchr(s, '.') != NULL;
}

static void print(const void *s) {
    puts(s);
}

int main(void) {
    MarkovChain *chain = NULL;
    if (!initialize_markov_chain(&chain)) return 1;
    chain->free_data = free;
    chain->copy_func = duplicate;
    chain->comp_func = compare;
    chain->is_last = terminal;
    chain->print_func = print;
    int status = 1;
    Node *a = add_to_database(chain, "kite");
    Node *b = add_to_database(chain, "flies.");
    Node *c = add_to_database(chain, "rises.");
    if (!a || !b || !c || a != add_to_database(chain, "kite")) goto done;
    if (add_node_to_frequency_list(a->data, b->data, chain) ||
        add_node_to_frequency_list(a->data, b->data, chain) ||
        add_node_to_frequency_list(a->data, c->data, chain) ||
        add_node_to_frequency_list(b->data, a->data, chain)) goto done;
    if (a->data->freq_lst_sz != 2 || b->data->freq_lst_sz != 0 ||
        a->data->frequency_list[0].frequency != 2 ||
        a->data->frequency_list[1].frequency != 1 ||
        get_first_random_node(chain) != a->data ||
        get_next_random_node(b->data) != NULL) goto done;
    status = 0;
done:
    free_markov_chain(&chain);
    return status || chain != NULL;
}
