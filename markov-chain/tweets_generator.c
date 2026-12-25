#include "markov_chain.h"
#include "args.h"
#include <string.h>

#define ALL_WORDS (-1)
#define LINE_BUFF_MAX 1000
#define DELIMITERS " \n\t\r"
#define ENDING_DOT '.'
#define MAX_TWEET_LEN 20

Node* process_word(char *word_str,
                   MarkovChain *markov_chain, Node *prev_word) {

    if(word_str == NULL) {
        return NULL;
    }

    Node* word = add_to_database(markov_chain, word_str);
    if(!word || add_node_to_frequency_list(prev_word->data, word->data, markov_chain)) {
        return NULL;
    }

    return word;
}

Node* process_first_word(MarkovChain* markov_chain, int *word_count,
                         char *tok, Node *prev_node) {
    Node *first_word;

    if(markov_chain->database->first == NULL)
    {
        first_word = create_node(markov_chain, tok);
        markov_chain->database->first = first_word;
        (*word_count)++;

        return first_word;

    }

    first_word = process_word(tok, markov_chain, prev_node);
    (*word_count)++;

    return first_word;
}

int fill_database(FILE *fp, int words_to_read, MarkovChain *markov_chain)
{
    Node *prev_node = NULL;
    int word_count = 0;
    char *tok = NULL;
    char line_buff[LINE_BUFF_MAX];

    if (fp == NULL) {
        return EXIT_FAILURE;
    }

    while((words_to_read == ALL_WORDS || word_count < words_to_read) &&
          fgets(line_buff, LINE_BUFF_MAX, fp)) {
        if (!strchr(line_buff, '\n') && !feof(fp)) {
            fprintf(stderr, "Use lines of at most %d bytes.\n", LINE_BUFF_MAX - 2);
            return EXIT_FAILURE;
        }
        tok = strtok(line_buff, DELIMITERS);
        if(tok == NULL)
        {
            continue;
        }

        prev_node =
                process_first_word(markov_chain, &word_count, tok, prev_node);

        if(!prev_node) return EXIT_FAILURE;
        while((tok = strtok(NULL, DELIMITERS)) != NULL &&
              (words_to_read == ALL_WORDS || word_count < words_to_read)) {

            word_count++;
            prev_node = process_word(tok, markov_chain, prev_node);
            if(!prev_node) {
                printf(ALLOCATION_ERROR_MESSAGE);
                return EXIT_FAILURE;
            }
        }
    }

    return ferror(fp) ? EXIT_FAILURE : EXIT_SUCCESS;
}

static bool is_sentence_end(const void *state) {
    const char *data = state;
    if (data[strlen(data) - 1] != ENDING_DOT)
    {
        return false;
    }

    return true;

}

static void print_word(const void *state) {
    const char *data = state;
    if(data[strlen(data) - 1] != ENDING_DOT) {
        printf("%s ", data);
        return;
    }

    printf("%s", data);
}

static void *copy_word(const void *state) {
    const char *data_ptr = state;
    char *new_data = malloc(strlen(data_ptr) + 1);
    if(new_data == NULL) {
        return NULL;
    }

    strcpy(new_data, data_ptr);
    return new_data;
}

static int compare_words(const void *a, const void *b) {
    return strcmp(a, b);
}

bool initialize_tweets_chain(MarkovChain **markov_chain)
{
    if(!initialize_markov_chain(markov_chain)) {
        return false;
    }

    (*markov_chain)->copy_func = copy_word;
    (*markov_chain)->comp_func = compare_words;
    (*markov_chain)->is_last = is_sentence_end;
    (*markov_chain)->free_data = free;
    (*markov_chain)->print_func = print_word;

    return true;
}

int main(int argc, char **argv) {
    int seed, count, limit = ALL_WORDS;
    if ((argc != 4 && argc != 5) || !number(argv[1], &seed, 0) ||
        !number(argv[2], &count, 1) ||
        (argc == 5 && !number(argv[4], &limit, 1))) {
        fprintf(stderr, "Usage: words SEED COUNT FILE [WORD_LIMIT]\n");
        return EXIT_FAILURE;
    }
    FILE *fp = fopen(argv[3], "r");
    if (!fp) {
        perror(argv[3]);
        return EXIT_FAILURE;
    }
    MarkovChain *chain = NULL;
    if (!initialize_tweets_chain(&chain)) {
        fclose(fp);
        return EXIT_FAILURE;
    }
    int status = fill_database(fp, limit, chain);
    fclose(fp);
    srand((unsigned int)seed);
    for (int i = 0; status == EXIT_SUCCESS && i < count; ++i) {
        MarkovNode *first = get_first_random_node(chain);
        if (!first) {
            fprintf(stderr, "No nonterminal words in the corpus.\n");
            status = EXIT_FAILURE;
            break;
        }
        printf("Sentence %d: ", i + 1);
        generate_random_sequence(chain, first, MAX_TWEET_LEN);
        putchar('\n');
    }
    free_markov_chain(&chain);
    return status;
}
