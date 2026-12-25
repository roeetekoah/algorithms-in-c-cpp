#include "markov_chain.h"

#define INITIAL_FREQ            1

/**
 * Get random number between 0 and max_number [0, max_number).
 * @param max_number
 * @return Random number
 */
int get_random_number(int max_number)
{
    return (int)((rand() / (RAND_MAX + 1.0)) * max_number);
}

MarkovNode* get_first_random_node(MarkovChain *markov_chain) {
    // Count eligible starts instead of repeatedly drawing terminal words.
    Node *head = markov_chain->database->first;
    int count = 0;
    for (Node *node = head; node; node = node->next) {
        if (!markov_chain->is_last(node->data->data)) ++count;
    }
    if (!count) return NULL;

    int index = get_random_number(count);
    for (Node *node = head; node; node = node->next) {
        if (!markov_chain->is_last(node->data->data) && index-- == 0)
            return node->data;
    }
    return NULL;
}

/**
 * @brief Get the total frequency count of all state
 * transitions of a given MarkovNode.
 *
 * @param node The MarkovNode to get the total frequency for.
 * @return int The total frequency.
 */
int get_total_freq(MarkovNode *node)
{
    int total_freq = 0;
    for(int i = 0; i < node->freq_lst_sz; i++) {
        total_freq += node->frequency_list[i].frequency;
    }

    return total_freq;

}

MarkovNode* get_next_random_node(MarkovNode *cur_markov_node) {
    int i, total_freq, rand_freq, cumulative_freq;

    if(cur_markov_node == NULL || cur_markov_node->freq_lst_sz == 0) {
        return NULL;
    }

    total_freq = get_total_freq(cur_markov_node);
    rand_freq = get_random_number(total_freq);

    cumulative_freq = 0;
    for(i = 0; i < cur_markov_node->freq_lst_sz; i++) {
        cumulative_freq += cur_markov_node->frequency_list[i].frequency;
        if(rand_freq < cumulative_freq) {
            break;
        }
    }

    return cur_markov_node->frequency_list[i].markov_node;
}

void generate_random_sequence(MarkovChain *markov_chain, MarkovNode
*first_node, int max_length) {
    int i = 0;

    if(markov_chain == NULL || max_length <= 0) {
        return;
    }

    MarkovNode *curr = first_node;
    if(curr == NULL) {
        curr = get_first_random_node(markov_chain);
    }

    if(!curr) return;
    do {
        if(curr->frequency_list == NULL || i == max_length - 1) {
            break;
        }

        markov_chain->print_func(curr->data);
        curr = get_next_random_node(curr);
        i++;

    }while(!markov_chain->is_last(curr->data) && i < max_length - 1);

    markov_chain->print_func(curr->data);
}

/**
 * @brief Free the memory allocated of a MarkovNode.
 *
 * @param node Double pointer to the MarkovNode to free.
 */
void free_markov_node(MarkovChain *markov_chain, MarkovNode **node)
{
    if((*node) == NULL) {
        return;
    }

    markov_chain->free_data((*node)->data);
    free((*node)->frequency_list);

    free(*node);
    *node = NULL;
}

void free_markov_chain(MarkovChain **chain_ptr) {
    Node* curr = (*chain_ptr)->database->first;
    Node* tmp;

    while(curr != NULL)
    {
        free_markov_node(*chain_ptr, &curr->data);
        tmp = curr;
        curr = curr->next;

        free(tmp);
    }

    free((*chain_ptr)->database);
    free(*chain_ptr);

    *chain_ptr = NULL;
}

/**
 * @brief Create an empty frequency list for a given MarkovNode.
 *
 * @param node The MarkovNode to create the frequency list for.
 * @return bool True if the list was created successfully, false otherwise.
 */
bool create_freq_list(MarkovNode *node)
{
    if(node == NULL || node->frequency_list != NULL)
    {
        return false;
    }

    node->frequency_list =
            (MarkovNodeFrequency*)malloc(sizeof(MarkovNodeFrequency));

    if(node->frequency_list == NULL) {
        return false;
    }

    node->freq_lst_cap = 1;
    node->freq_lst_sz = 0;

    return true;
}

/**
 * @brief Search for a MarkovNode in the frequency list of a given node.
 *
 * @param node The MarkovNode whose frequency list is being searched.
 * @param needle The MarkovNode to search for.
 * @return MarkovNodeFrequency* Pointer to the found frequency node,
 * or NULL if not found.
 */
MarkovNodeFrequency* search_freq_node(MarkovNode *node, MarkovNode *needle) {
    int i = 0;

    if(node == NULL || node->frequency_list == NULL) {
        return NULL;
    }

    while(i < node->freq_lst_sz) {
        if(node->frequency_list[i].markov_node != needle) {
            i++;
            continue;
        }

        return &(node->frequency_list[i]);
    }

    return NULL;
}

/**
 * @brief Adjust the capacity of the frequency list of a given MarkovNode.
 *
 * @param node The MarkovNode whose frequency list capacity is being adjusted.
 * @return bool True if the list was adjusted successfully, false otherwise.
 */
bool adjust_freq_list(MarkovNode *node) {
    MarkovNodeFrequency *tmp;
    size_t new_size;

    if(node->freq_lst_sz <= node->freq_lst_cap){
        return true;
    }

    new_size = sizeof(MarkovNodeFrequency) * node->freq_lst_sz;
    tmp = (MarkovNodeFrequency *)realloc(node->frequency_list,
                                         new_size);

    if(tmp == NULL)
    {
        return false;
    }

    node->freq_lst_cap = node->freq_lst_sz;
    node->frequency_list = tmp;

    return true;
}

int add_node_to_frequency_list(MarkovNode *first_node, MarkovNode *second_node,
                               MarkovChain *markov_chain) {
    int new_ind;

    if(markov_chain->is_last(first_node->data)) {
        return 0;
    }

    if(first_node->frequency_list == NULL) {
        if(!create_freq_list(first_node)) {
            return 1;
        }
    }

    MarkovNodeFrequency *freq_node = search_freq_node(first_node,
                                                      second_node);
    if(freq_node != NULL) {
        freq_node->frequency += 1;
        return 0;
    }

    first_node->freq_lst_sz++;
    if(!adjust_freq_list(first_node)) {
        first_node->freq_lst_sz--;
        return 1;
    }

    new_ind = first_node->freq_lst_sz - 1;
    first_node->frequency_list[new_ind].markov_node = second_node;
    first_node->frequency_list[new_ind].frequency = INITIAL_FREQ;

    return 0;
}

Node* get_node_from_database(MarkovChain *markov_chain, void *data_ptr) {
    Node* curr = markov_chain->database->first;
    while(curr != NULL) {
        if(markov_chain->comp_func(data_ptr,
                                   curr->data->data) != 0) {
            curr = curr->next;
            continue;
        }

        return curr;
    }

    return NULL;
}

Node* create_node(MarkovChain *markov_chain, void *data_ptr) {
    Node* new_node = malloc(sizeof(Node));
    if(new_node == NULL) {
        printf(ALLOCATION_ERROR_MESSAGE);
        return NULL;
    }

    new_node->data = calloc(1, sizeof(MarkovNode));
    if(new_node->data == NULL) {
        printf(ALLOCATION_ERROR_MESSAGE);
        free(new_node);
        return NULL;
    }

    new_node->data->data = markov_chain->copy_func(data_ptr);
    if (!new_node->data->data) {
        free(new_node->data);
        free(new_node);
        return NULL;
    }

    new_node->next = NULL;
    return new_node;
}

/**
 * @brief Get the last node in the Markov chain's database.
 *
 * @param markov_chain The Markov chain.
 * @return Node* Pointer to the last node.
 */
Node* get_end_node(MarkovChain *markov_chain)
{
    Node *curr = markov_chain->database->first;
    while(curr != NULL && curr->next != NULL) {
        curr = curr->next;
    }

    return curr;
}

Node* add_to_database(MarkovChain *markov_chain, void *data_ptr) {
    Node* curr;
    Node* end;

    curr = get_node_from_database(markov_chain, data_ptr);
    if(curr != NULL) {
        return curr;
    }

    end = get_end_node(markov_chain);
    curr = create_node(markov_chain, data_ptr);
    if(curr == NULL) {
        return NULL;
    }

    if(end == NULL) {
        markov_chain->database->first = curr;
        return curr;
    }

    end->next = curr;
    return curr;
}

bool initialize_markov_chain(MarkovChain **p_markov_chain) {
    (*p_markov_chain) = malloc(sizeof(MarkovChain));
    if((*p_markov_chain) == NULL)
    {
        return false;
    }

    (*p_markov_chain)->database = malloc(sizeof(LinkedList));
    if((*p_markov_chain)->database == NULL)
    {
        free(*p_markov_chain);
        *p_markov_chain = NULL;
        return false;
    }

    (*p_markov_chain)->database->first = NULL;
    return true;
}
