//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

typedef struct TrieNode {
    bool is_word;
    struct TrieNode *children[26];
} TrieNode;

TrieNode *create_trie_node() {
    TrieNode *node = malloc(sizeof(TrieNode));
    node->is_word = false;
    for (int i = 0; i < 26; i++) {
        node->children[i] = NULL;
    }
    return node;
}

void insert_word(TrieNode *root, char *word) {
    if (word == NULL) {
        return;
    }

    TrieNode *current_node = root;
    while (*word != '\0') {
        int index = tolower(*word) - 'a';
        if (current_node->children[index] == NULL) {
            current_node->children[index] = create_trie_node();
        }
        current_node = current_node->children[index];
        word++;
    }
    current_node->is_word = true;
}

bool search_word(TrieNode *root, char *word) {
    if (word == NULL) {
        return false;
    }

    TrieNode *current_node = root;
    while (*word != '\0') {
        int index = tolower(*word) - 'a';
        if (current_node->children[index] == NULL) {
            return false;
        }
        current_node = current_node->children[index];
        word++;
    }
    return current_node->is_word;
}

void suggest_words(TrieNode *root, char *prefix, char **suggestions, int *num_suggestions) {
    if (prefix == NULL) {
        return;
    }

    TrieNode *current_node = root;
    while (*prefix != '\0') {
        int index = tolower(*prefix) - 'a';
        if (current_node->children[index] == NULL) {
            return;
        }
        current_node = current_node->children[index];
        prefix++;
    }

    suggest_words_helper(current_node, prefix, suggestions, num_suggestions);
}

void suggest_words_helper(TrieNode *root, char *prefix, char **suggestions, int *num_suggestions) {
    if (root->is_word) {
        suggestions[*num_suggestions] = strdup(prefix);
        (*num_suggestions)++;
    }

    for (int i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            char new_prefix[strlen(prefix) + 2];
            strcpy(new_prefix, prefix);
            new_prefix[strlen(prefix)] = i + 'a';
            new_prefix[strlen(prefix) + 1] = '\0';
            suggest_words_helper(root->children[i], new_prefix, suggestions, num_suggestions);
        }
    }
}

void free_trie(TrieNode *root) {
    if (root == NULL) {
        return;
    }

    for (int i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            free_trie(root->children[i]);
        }
    }
    free(root);
}

int load_dictionary(TrieNode *root, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    char word[100];
    while (fscanf(file, "%s", word) != EOF) {
        insert_word(root, word);
    }

    fclose(file);
    return 0;
}

bool is_valid_word(char *word) {
    if (word == NULL) {
        return false;
    }

    while (*word != '\0') {
        if (!isalpha(*word)) {
            return false;
        }
        word++;
    }

    return true;
}

int main() {
    TrieNode *root = create_trie_node();

    int num_words = load_dictionary(root, "words.txt");
    if (num_words < 0) {
        printf("Error loading dictionary!\n");
        return 1;
    }

    char input[100];
    printf("Enter a word or phrase: ");
    scanf("%s", input);

    if (!is_valid_word(input)) {
        printf("Invalid input!\n");
        return 1;
    }

    if (search_word(root, input)) {
        printf("The word or phrase is spelled correctly!\n");
    } else {
        printf("The word or phrase is spelled incorrectly!\n");

        char **suggestions = malloc(sizeof(char *) * 10);
        int num_suggestions = 0;
        suggest_words(root, input, suggestions, &num_suggestions);

        if (num_suggestions == 0) {
            printf("No suggestions found!\n");
        } else {
            printf("Suggestions:\n");
            for (int i = 0; i < num_suggestions; i++) {
                printf("%s\n", suggestions[i]);
                free(suggestions[i]);
            }
            free(suggestions);
        }
    }

    free_trie(root);
    return 0;
}