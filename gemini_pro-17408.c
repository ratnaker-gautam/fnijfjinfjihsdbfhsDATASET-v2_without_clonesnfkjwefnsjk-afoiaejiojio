//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node_t;

int main() {
    // Create a hash table to store the word frequencies.
    node_t *hash_table[26];
    for (int i = 0; i < 26; i++) {
        hash_table[i] = NULL;
    }

    // Read the input text.
    char *text = NULL;
    size_t len = 0;
    getline(&text, &len, stdin);

    // Tokenize the input text.
    char *token = strtok(text, " ");
    while (token != NULL) {
        // Convert the token to lowercase.
        for (int i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        // Get the hash value for the token.
        int hash_value = token[0] - 'a';

        // Check if the token is already in the hash table.
        node_t *node = hash_table[hash_value];
        while (node != NULL) {
            if (strcmp(node->word, token) == 0) {
                node->count++;
                break;
            }
            node = node->next;
        }

        // If the token is not in the hash table, add it.
        if (node == NULL) {
            node = malloc(sizeof(node_t));
            node->word = strdup(token);
            node->count = 1;
            node->next = hash_table[hash_value];
            hash_table[hash_value] = node;
        }

        // Get the next token.
        token = strtok(NULL, " ");
    }

    // Print the word frequencies.
    for (int i = 0; i < 26; i++) {
        node_t *node = hash_table[i];
        while (node != NULL) {
            printf("%s: %d\n", node->word, node->count);
            node = node->next;
        }
    }

    // Free the memory allocated for the hash table.
    for (int i = 0; i < 26; i++) {
        node_t *node = hash_table[i];
        while (node != NULL) {
            node_t *next = node->next;
            free(node->word);
            free(node);
            node = next;
        }
    }

    // Free the memory allocated for the input text.
    free(text);

    return 0;
}