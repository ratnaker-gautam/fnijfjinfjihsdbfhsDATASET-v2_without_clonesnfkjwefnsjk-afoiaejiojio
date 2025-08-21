//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_SIZE  50
#define MAX_DICT_SIZE 1000

typedef struct node {
    char *word;
    struct node *next;
} node_t;

node_t *dict[MAX_DICT_SIZE];

void init_dict() {
    for (int i = 0; i < MAX_DICT_SIZE; i++) {
        dict[i] = NULL;
    }
}

void insert_word(char *word) {
    int hash = tolower(word[0]) - 'a';
    if (hash < 0 || hash >= MAX_DICT_SIZE) {
        fprintf(stderr, "Invalid word: %s\n", word);
        return;
    }
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->word = strdup(word);
    new_node->next = dict[hash];
    dict[hash] = new_node;
}

bool check_word(char *word) {
    int hash = tolower(word[0]) - 'a';
    if (hash < 0 || hash >= MAX_DICT_SIZE) {
        return false;
    }
    node_t *curr = dict[hash];
    while (curr != NULL) {
        if (strcmp(curr->word, word) == 0) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

void free_dict() {
    for (int i = 0; i < MAX_DICT_SIZE; i++) {
        node_t *curr = dict[i];
        while (curr != NULL) {
            node_t *next = curr->next;
            free(curr->word);
            free(curr);
            curr = next;
        }
    }
}

int main() {
    init_dict();
    FILE *dict_file = fopen("dictionary.txt", "r");
    if (dict_file == NULL) {
        fprintf(stderr, "Error opening dictionary file\n");
        return EXIT_FAILURE;
    }
    char line[MAX_WORD_SIZE];
    while (fgets(line, MAX_WORD_SIZE, dict_file)) {
        line[strlen(line) - 1] = '\0';  // remove newline character
        insert_word(line);
    }
    fclose(dict_file);

    char word[MAX_WORD_SIZE];
    while (true) {
        printf("Enter a word (q to quit): ");
        scanf("%s", word);
        if (strcmp(word, "q") == 0) {
            break;
        }
        if (check_word(word)) {
            printf("%s is a valid word\n", word);
        } else {
            printf("%s is not a valid word\n", word);
        }
    }

    free_dict();

    return EXIT_SUCCESS;
}