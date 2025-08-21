//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_CHAR 26
#define WORD_SIZE 50
#define DICTIONARY_SIZE 10000

typedef struct TrieNode {
    struct TrieNode *children[MAX_CHAR];
    bool isEndOfWord;
} TrieNode;

void loadDictionary(const char *filename, TrieNode **root) {
    FILE *fp = fopen(filename, "r");
    char word[WORD_SIZE];
    TrieNode *current = *root;

    while (fscanf(fp, "%s", word) > 0) {
        current = root;

        for (int i = 0; word[i] != '\0'; i++) {
            int index = tolower(word[i]) - 'a';

            if (current->children[index] == NULL) {
                current->children[index] = malloc(sizeof(TrieNode));
                current->children[index]->isEndOfWord = false;
            }

            current = current->children[index];
        }

        current->isEndOfWord = true;
    }

    fclose(fp);
}

bool searchWord(const char *word, TrieNode *root) {
    TrieNode *current = root;

    for (int i = 0; word[i] != '\0'; i++) {
        int index = tolower(word[i]) - 'a';

        if (current->children[index] == NULL) {
            return false;
        }

        current = current->children[index];
    }

    return current != NULL && current->isEndOfWord;
}

void freeTrie(TrieNode *node) {
    for (int i = 0; i < MAX_CHAR; i++) {
        if (node->children[i] != NULL) {
            freeTrie(node->children[i]);
            free(node->children[i]);
        }
    }

    free(node);
}

int main() {
    TrieNode *root = NULL;

    loadDictionary("dictionary.txt", &root);

    while (true) {
        printf("\nEnter a word or type 'quit' to exit: ");
        char word[WORD_SIZE];
        scanf("%s", word);

        if (strcmp(word, "quit") == 0) {
            break;
        }

        if (searchWord(word, root)) {
            printf("Correct!\n");
        } else {
            printf("Incorrect! Try again.\n");
        }
    }

    freeTrie(root);

    return 0;
}