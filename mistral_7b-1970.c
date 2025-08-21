//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 26

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    int is_end_of_word;
} TrieNode;

void load_dictionary(const char *filename, TrieNode *root) {
    FILE *file = fopen(filename, "r");
    char word[50];

    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file.\n");
        exit(1);
    }

    while (fscanf(file, "%s", word) != EOF) {
        add_word(word, root);
    }

    fclose(file);
}

void add_word(const char *word, TrieNode *node) {
    TrieNode *current = node;

    for (int i = 0; word[i]; i++) {
        int index = tolower(word[i]) - 'a';

        if (!current->children[index]) {
            current->children[index] = malloc(sizeof(TrieNode));
            memset(current->children[index], 0, sizeof(TrieNode));
        }

        current = current->children[index];
    }

    current->is_end_of_word = 1;
}

int search_word(const char *word, TrieNode *node) {
    TrieNode *current = node;

    for (int i = 0; word[i]; i++) {
        int index = tolower(word[i]) - 'a';

        if (!current->children[index]) {
            return 0;
        }

        current = current->children[index];
    }

    return current != NULL && current->is_end_of_word;
}

int check_spell(const char *word, TrieNode *root) {
    return search_word(word, root);
}

int main() {
    TrieNode *root = malloc(sizeof(TrieNode));
    memset(root, 0, sizeof(TrieNode));

    load_dictionary("dictionary.txt", root);

    char word[50];

    while (1) {
        printf("Enter a word to check: ");
        scanf("%s", word);

        int result = check_spell(word, root);

        if (result) {
            printf("The word '%s' is spelled correctly.\n", word);
        } else {
            printf("The word '%s' is not in the dictionary.\n", word);
        }

        printf("Do you want to check another word? (y/n): ");
        char choice;
        scanf(" %c", &choice);

        if (choice == 'n') {
            break;
        }
    }

    free(root);

    return 0;
}