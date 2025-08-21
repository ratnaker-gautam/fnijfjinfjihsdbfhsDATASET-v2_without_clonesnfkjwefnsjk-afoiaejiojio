//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 26

struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    bool is_end_of_word;
};

void load_dictionary(const char *filename, struct TrieNode **root) {
    FILE *file = fopen(filename, "r");
    char word[50];
    int length;
    struct TrieNode *current = NULL;

    if (file == NULL) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fscanf(file, "%s%n", word, &length) != EOF) {
        current = root;

        for (int i = 0; i < length; i++) {
            int index = tolower(word[i]) - 'a';
            if (current->children[index] == NULL) {
                current->children[index] = calloc(1, sizeof(struct TrieNode));
            }
            current = current->children[index];
        }

        current->is_end_of_word = true;
    }

    fclose(file);
}

bool search_word(const struct TrieNode *node, const char *word, int length) {
    for (int i = 0; i < length; i++) {
        int index = tolower(word[i]) - 'a';
        if (node->children[index] == NULL) {
            return false;
        }
        node = node->children[index];
    }

    return node->is_end_of_word;
}

bool check_word(const char *word) {
    struct TrieNode *root = NULL;
    bool result = false;

    load_dictionary("dictionary.txt", &root);
    result = search_word(root, word, strlen(word));
    free_trie(root);

    return result;
}

void free_trie(struct TrieNode *node) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            free_trie(node->children[i]);
        }
    }

    free(node);
}

int main() {
    char word[50];

    while (scanf("%s", word) != EOF) {
        if (!check_word(word)) {
            printf("Misspelled word: %s\n", word);
        }
    }

    return EXIT_SUCCESS;
}