//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node for the trie
struct TrieNode {
    char letter;
    struct TrieNode *children[26];
    int is_word;
};

// Create a new trie node
struct TrieNode* create_trie_node(char letter) {
    struct TrieNode *node = (struct TrieNode*)malloc(sizeof(struct TrieNode));
    node->letter = letter;
    for (int i = 0; i < 26; i++) {
        node->children[i] = NULL;
    }
    node->is_word = 0;
    return node;
}

// Insert a word into the trie
void insert_word(struct TrieNode *root, char *word) {
    int i, index;
    struct TrieNode *current = root;
    for (i = 0; word[i] != '\0'; i++) {
        index = word[i] - 'a';
        if (current->children[index] == NULL) {
            current->children[index] = create_trie_node(word[i]);
        }
        current = current->children[index];
    }
    current->is_word = 1;
}

// Check if a word is in the trie
int is_word_in_trie(struct TrieNode *root, char *word) {
    int i, index;
    struct TrieNode *current = root;
    for (i = 0; word[i] != '\0'; i++) {
        index = word[i] - 'a';
        if (current->children[index] == NULL) {
            return 0;
        }
        current = current->children[index];
    }
    return current->is_word;
}

// Free the trie
void free_trie(struct TrieNode *root) {
    int i;
    for (i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            free_trie(root->children[i]);
        }
    }
    free(root);
}

// Load the dictionary into the trie
void load_dictionary(struct TrieNode *root, char *filename) {
    FILE *fp;
    char word[100];
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening dictionary file\n");
        exit(1);
    }
    while (fscanf(fp, "%s", word) != EOF) {
        insert_word(root, word);
    }
    fclose(fp);
}

// Check if a word is spelled correctly
int is_word_spelled_correctly(struct TrieNode *root, char *word) {
    return is_word_in_trie(root, word);
}

// Get suggestions for a misspelled word
void get_suggestions(struct TrieNode *root, char *word, char *suggestions[]) {
    int i, index;
    struct TrieNode *current = root;
    for (i = 0; word[i] != '\0'; i++) {
        index = word[i] - 'a';
        if (current->children[index] == NULL) {
            return;
        }
        current = current->children[index];
    }
    // Get all the words starting from the current node
    int j = 0;
    char suggestion[100];
    get_all_words(current, suggestion, &j, suggestions);
}

// Get all the words starting from a given node
void get_all_words(struct TrieNode *root, char *suggestion, int *j, char *suggestions[]) {
    int i;
    if (root->is_word) {
        strcpy(suggestions[*j], suggestion);
        (*j)++;
    }
    for (i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            suggestion[*j] = root->children[i]->letter;
            (*j)++;
            get_all_words(root->children[i], suggestion, j, suggestions);
            (*j)--;
        }
    }
}

// Print the suggestions
void print_suggestions(char *suggestions[], int num_suggestions) {
    int i;
    for (i = 0; i < num_suggestions; i++) {
        printf("%s\n", suggestions[i]);
    }
}

// Main function
int main() {
    // Create the root of the trie
    struct TrieNode *root = create_trie_node(' ');

    // Load the dictionary into the trie
    load_dictionary(root, "dictionary.txt");

    // Check if a word is spelled correctly
    char word[100];
    printf("Enter a word: ");
    scanf("%s", word);
    if (is_word_spelled_correctly(root, word)) {
        printf("The word is spelled correctly\n");
    } else {
        printf("The word is misspelled\n");

        // Get suggestions for the misspelled word
        char *suggestions[100];
        int num_suggestions = 0;
        get_suggestions(root, word, suggestions);

        // Print the suggestions
        printf("Suggestions:\n");
        print_suggestions(suggestions, num_suggestions);
    }

    // Free the trie
    free_trie(root);

    return 0;
}