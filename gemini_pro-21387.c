//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

// Trie node
struct TrieNode {
    struct TrieNode *children[26];
    int is_word;
};

// Create a new Trie node
struct TrieNode *create_trie_node() {
    struct TrieNode *node = malloc(sizeof(struct TrieNode));
    for (int i = 0; i < 26; i++) {
        node->children[i] = NULL;
    }
    node->is_word = 0;
    return node;
}

// Insert a word into the Trie
void insert_word(struct TrieNode *root, char *word) {
    struct TrieNode *curr = root;
    for (int i = 0; word[i] != '\0'; i++) {
        int index = tolower(word[i]) - 'a';
        if (curr->children[index] == NULL) {
            curr->children[index] = create_trie_node();
        }
        curr = curr->children[index];
    }
    curr->is_word = 1;
}

// Search for a word in the Trie
int search_word(struct TrieNode *root, char *word) {
    struct TrieNode *curr = root;
    for (int i = 0; word[i] != '\0'; i++) {
        int index = tolower(word[i]) - 'a';
        if (curr->children[index] == NULL) {
            return 0;
        }
        curr = curr->children[index];
    }
    return curr->is_word;
}

// Load the dictionary into the Trie
void load_dictionary(struct TrieNode *root, char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening dictionary file");
        exit(1);
    }

    char word[MAX_WORD_LEN];
    while (fscanf(fp, "%s", word) != EOF) {
        insert_word(root, word);
    }

    fclose(fp);
}

// Check the spelling of a word
int check_spelling(struct TrieNode *root, char *word) {
    return search_word(root, word);
}

// Get suggestions for misspelled words
void get_suggestions(struct TrieNode *root, char *word, char *suggestions[]) {
    int i = 0;
    struct TrieNode *curr = root;
    for (i = 0; word[i] != '\0'; i++) {
        int index = tolower(word[i]) - 'a';
        if (curr->children[index] == NULL) {
            break;
        }
        curr = curr->children[index];
    }

    if (curr == NULL || curr->is_word == 0) {
        // No suggestions found
        suggestions[0] = NULL;
        return;
    }

    // Get all words from the current node
    int count = 0;
    get_words(curr, word + i, suggestions, &count);
}

// Get all words from a Trie node
void get_words(struct TrieNode *root, char *prefix, char *suggestions[], int *count) {
    if (root->is_word) {
        suggestions[*count] = strdup(prefix);
        (*count)++;
    }

    for (int i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            char new_prefix[MAX_WORD_LEN];
            strcpy(new_prefix, prefix);
            new_prefix[strlen(prefix)] = 'a' + i;
            get_words(root->children[i], new_prefix, suggestions, count);
        }
    }
}

// Free the Trie
void free_trie(struct TrieNode *root) {
    for (int i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            free_trie(root->children[i]);
        }
    }
    free(root);
}

int main() {
    // Create the root of the Trie
    struct TrieNode *root = create_trie_node();

    // Load the dictionary into the Trie
    load_dictionary(root, "dictionary.txt");

    // Check the spelling of a word
    char word[MAX_WORD_LEN];
    printf("Enter a word: ");
    scanf("%s", word);
    if (check_spelling(root, word)) {
        printf("The word is spelled correctly.\n");
    } else {
        printf("The word is misspelled.\n");

        // Get suggestions for the misspelled word
        char *suggestions[MAX_WORDS];
        get_suggestions(root, word, suggestions);
        if (suggestions[0] != NULL) {
            printf("Suggestions:\n");
            for (int i = 0; suggestions[i] != NULL; i++) {
                printf("%s\n", suggestions[i]);
            }
        } else {
            printf("No suggestions found.\n");
        }
    }

    // Free the Trie
    free_trie(root);

    return 0;
}