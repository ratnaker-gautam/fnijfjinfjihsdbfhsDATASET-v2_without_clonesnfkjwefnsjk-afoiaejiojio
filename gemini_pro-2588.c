//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 64

struct TrieNode {
    bool is_word;
    struct TrieNode *children[26];
};

struct Trie {
    struct TrieNode *root;
};

struct TrieNode *create_trie_node() {
    struct TrieNode *new_node = malloc(sizeof(struct TrieNode));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->is_word = false;
    for (int i = 0; i < 26; i++) {
        new_node->children[i] = NULL;
    }
    return new_node;
}

struct Trie *create_trie() {
    struct Trie *new_trie = malloc(sizeof(struct Trie));
    if (new_trie == NULL) {
        return NULL;
    }
    new_trie->root = create_trie_node();
    if (new_trie->root == NULL) {
        free(new_trie);
        return NULL;
    }
    return new_trie;
}

void insert_word_into_trie(struct Trie *trie, char *word) {
    struct TrieNode *current_node = trie->root;
    for (int i = 0; i < strlen(word); i++) {
        int index = tolower(word[i]) - 'a';
        if (current_node->children[index] == NULL) {
            current_node->children[index] = create_trie_node();
        }
        current_node = current_node->children[index];
    }
    current_node->is_word = true;
}

bool is_valid_word(struct Trie *trie, char *word) {
    struct TrieNode *current_node = trie->root;
    for (int i = 0; i < strlen(word); i++) {
        int index = tolower(word[i]) - 'a';
        if (current_node->children[index] == NULL) {
            return false;
        }
        current_node = current_node->children[index];
    }
    return current_node->is_word;
}

void free_trie(struct Trie *trie) {
    free_trie_node(trie->root);
    free(trie);
}

void free_trie_node(struct TrieNode *node) {
    for (int i = 0; i < 26; i++) {
        if (node->children[i] != NULL) {
            free_trie_node(node->children[i]);
        }
    }
    free(node);
}

int main() {
    struct Trie *trie = create_trie();
    char *words[] = {"apple", "banana", "cherry", "dog", "elephant", "fish", "grape", "horse", "ice cream", "juice"};
    for (int i = 0; i < 10; i++) {
        insert_word_into_trie(trie, words[i]);
    }

    char input[MAX_WORD_LENGTH];
    printf("Enter a word to check if it is spelled correctly: ");
    scanf("%s", input);

    if (is_valid_word(trie, input)) {
        printf("%s is spelled correctly.\n", input);
    } else {
        printf("%s is spelled incorrectly.\n", input);
        printf("Suggested corrections:\n");
        for (int i = 0; i < 10; i++) {
            if (strcmp(input, words[i]) != 0) {
                printf(" - %s\n", words[i]);
            }
        }
    }
    free_trie(trie);
    return 0;
}