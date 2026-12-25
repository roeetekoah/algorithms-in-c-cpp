#pragma once
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define ALLOCATION_ERROR_MESSAGE "Allocation failed\n"

typedef struct MarkovNode MarkovNode;
typedef struct Node {
    MarkovNode *data;
    struct Node *next;
} Node;

typedef struct {
    Node *first;
} LinkedList;

typedef struct {
    MarkovNode *markov_node;
    int frequency;
} MarkovNodeFrequency;

struct MarkovNode {
    void *data;
    MarkovNodeFrequency *frequency_list;
    int freq_lst_sz;
    int freq_lst_cap;
};

// Set all five callbacks before adding the first state. Each distinct
// state is copied once, owned by the chain and shared by all its edges.
typedef struct {
    LinkedList *database;
    void (*print_func)(const void *);
    int (*comp_func)(const void *, const void *);
    void (*free_data)(void *);
    void *(*copy_func)(const void *);
    bool (*is_last)(const void *);
} MarkovChain;

bool initialize_markov_chain(MarkovChain **chain);
void free_markov_chain(MarkovChain **chain);
Node *create_node(MarkovChain *chain, void *data);
Node *get_node_from_database(MarkovChain *chain, void *data);
Node *add_to_database(MarkovChain *chain, void *data);
int add_node_to_frequency_list(MarkovNode *from, MarkovNode *to, MarkovChain *chain);
MarkovNode *get_first_random_node(MarkovChain *chain);
MarkovNode *get_next_random_node(MarkovNode *current);
void generate_random_sequence(MarkovChain *chain, MarkovNode *first, int max_length);
