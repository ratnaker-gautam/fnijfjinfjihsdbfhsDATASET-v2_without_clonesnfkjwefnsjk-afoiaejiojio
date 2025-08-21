//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_LEN 100

// Custom hash function
unsigned int hash(const char *str) {
    unsigned int h = 0;
    while (*str) {
        h = (h << 5) - h + *str++;
    }
    return h;
}

// Node for storing words in the hash table
typedef struct node {
    char word[MAX_LEN];
    struct node *next;
} node_t;

// Hash table for storing words
node_t *hash_table[MAX_WORDS];

// Initializes the hash table
void init_hash_table() {
    for (int i = 0; i < MAX_WORDS; i++) {
        hash_table[i] = NULL;
    }
}

// Inserts a word into the hash table
void insert_word(const char *word) {
    unsigned int h = hash(word);
    node_t *new_node = malloc(sizeof(node_t));
    strcpy(new_node->word, word);
    new_node->next = hash_table[h];
    hash_table[h] = new_node;
}

// Checks if a word is in the hash table
int is_word_in_table(const char *word) {
    unsigned int h = hash(word);
    node_t *curr = hash_table[h];
    while (curr != NULL) {
        if (!strcmp(curr->word, word)) {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

// Loads words from a file into the hash table
void load_words_from_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LEN];
    while (fgets(line, MAX_LEN, fp) != NULL) {
        char *word = strtok(line, " \n");
        while (word != NULL) {
            insert_word(word);
            word = strtok(NULL, " \n");
        }
    }

    fclose(fp);
}

// Checks the spelling of a word
int check_spelling(const char *word) {
    return is_word_in_table(word);
}

// Gets suggestions for a misspelled word
char **get_suggestions(const char *word) {
    // TODO: Implement this function
    return NULL;
}

// Main function
int main() {
    init_hash_table();
    load_words_from_file("words.txt");

    char input[MAX_LEN];
    printf("Enter a word to check its spelling: ");
    scanf("%s", input);

    int is_correct = check_spelling(input);
    if (is_correct) {
        printf("The word '%s' is spelled correctly.\n", input);
    } else {
        printf("The word '%s' is misspelled.\n", input);
        char **suggestions = get_suggestions(input);
        if (suggestions != NULL) {
            printf("Suggestions: ");
            for (int i = 0; suggestions[i] != NULL; i++) {
                printf("%s ", suggestions[i]);
            }
            printf("\n");
            free(suggestions);
        }
    }

    return 0;
}