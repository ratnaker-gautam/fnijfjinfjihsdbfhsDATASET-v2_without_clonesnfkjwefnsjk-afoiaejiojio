//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define ALPHABET_SIZE 26
#define DICTIONARY_SIZE 10000

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    bool is_end_of_word;
} TrieNode;

void load_dictionary(const char *filename, TrieNode **root) {
    FILE *file = fopen(filename, "r");
    char word[DICTIONARY_SIZE];
    TrieNode *current = NULL;
    while (fscanf(file, "%s%*c", word) > 0) {
        current = *root;
        for (int i = 0; i < strlen(word); i++) {
            int index = tolower(word[i]) - 'a';
            if (current->children[index] == NULL) {
                current->children[index] = calloc(1, sizeof(TrieNode));
            }
            current = current->children[index];
        }
        current->is_end_of_word = true;
    }
    fclose(file);
}

bool search_word(const char *word, TrieNode *root) {
    TrieNode *current = root;
    for (int i = 0; i < strlen(word); i++) {
        int index = tolower(word[i]) - 'a';
        if (current->children[index] == NULL) {
            return false;
        }
        current = current->children[index];
    }
    return current != NULL && current->is_end_of_word;
}

bool check_spell(const char *word) {
    TrieNode *root = NULL;
    bool result = false;

    load_dictionary("dictionary.txt", &root);
    result = search_word(word, root);

    free_trie(root);
    return result;
}

void free_trie(TrieNode *node) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            free_trie(node->children[i]);
        }
    }
    free(node);
}

int main() {
    char word[DICTIONARY_SIZE];

    while (1) {
        printf("Enter a word: ");
        scanf("%s%*c", word);

        if (check_spell(word)) {
            printf("The word '%s' is spelled correctly.\n", word);
        } else {
            printf("The word '%s' is not in the dictionary.\n", word);
        }
    }

    return 0;
}