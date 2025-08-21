//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum word length
#define MAX_WORD_LENGTH 20

// Create a node for the trie
typedef struct trie_node {
    bool is_word;
    struct trie_node *children[26];
} trie_node;

// Create a new trie node
trie_node *create_trie_node() {
    trie_node *node = malloc(sizeof(trie_node));
    node->is_word = false;
    for (int i = 0; i < 26; i++) {
        node->children[i] = NULL;
    }
    return node;
}

// Insert a word into the trie
void insert_word(trie_node *root, char *word) {
    // Convert the word to lowercase
    for (int i = 0; i < strlen(word); i++) {
        word[i] = tolower(word[i]);
    }

    // Insert the word into the trie
    trie_node *current = root;
    for (int i = 0; i < strlen(word); i++) {
        int index = word[i] - 'a';
        if (current->children[index] == NULL) {
            current->children[index] = create_trie_node();
        }
        current = current->children[index];
    }

    // Mark the last node as a word
    current->is_word = true;
}

// Check if a word is in the trie
bool check_word(trie_node *root, char *word) {
    // Convert the word to lowercase
    for (int i = 0; i < strlen(word); i++) {
        word[i] = tolower(word[i]);
    }

    // Check if the word is in the trie
    trie_node *current = root;
    for (int i = 0; i < strlen(word); i++) {
        int index = word[i] - 'a';
        if (current->children[index] == NULL) {
            return false;
        }
        current = current->children[index];
    }

    // Return true if the word is in the trie
    return current->is_word;
}

// Free the trie
void free_trie(trie_node *root) {
    for (int i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            free_trie(root->children[i]);
        }
    }
    free(root);
}

// Load the dictionary into the trie
trie_node *load_dictionary(char *filename) {
    // Create a new trie
    trie_node *root = create_trie_node();

    // Open the dictionary file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening dictionary file\n");
        return NULL;
    }

    // Read each word from the dictionary file
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) != EOF) {
        // Insert the word into the trie
        insert_word(root, word);
    }

    // Close the dictionary file
    fclose(file);

    // Return the trie
    return root;
}

// Check the spelling of a word
bool check_spelling(trie_node *root, char *word) {
    // Check if the word is in the trie
    bool is_correct = check_word(root, word);

    // If the word is not in the trie, suggest some corrections
    if (!is_correct) {
        printf("The word \"%s\" is not in the dictionary.\n", word);
        printf("Did you mean:\n");

        // Get all the words in the trie that start with the same prefix
        char prefix[MAX_WORD_LENGTH];
        for (int i = 0; i < strlen(word); i++) {
            prefix[i] = word[i];
        }
        prefix[strlen(word)] = '\0';

        trie_node *current = root;
        for (int i = 0; i < strlen(prefix); i++) {
            int index = word[i] - 'a';
            current = current->children[index];
        }

        // Print all the words in the trie that start with the same prefix
        print_words(current, prefix);
    }

    return is_correct;
}

// Print all the words in the trie that start with a given prefix
void print_words(trie_node *root, char *prefix) {
    if (root->is_word) {
        printf("  %s\n", prefix);
    }

    for (int i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            char new_prefix[MAX_WORD_LENGTH];
            strcpy(new_prefix, prefix);
            new_prefix[strlen(prefix)] = 'a' + i;
            new_prefix[strlen(prefix) + 1] = '\0';
            print_words(root->children[i], new_prefix);
        }
    }
}

// Main function
int main() {
    // Load the dictionary into the trie
    trie_node *root = load_dictionary("dictionary.txt");

    // Get the word to check from the user
    char word[MAX_WORD_LENGTH];
    printf("Enter a word to check: ");
    scanf("%s", word);

    // Check the spelling of the word
    bool is_correct = check_spelling(root, word);

    // Print the result
    if (is_correct) {
        printf("The word \"%s\" is spelled correctly.\n", word);
    } else {
        printf("The word \"%s\" is spelled incorrectly.\n", word);
    }

    // Free the trie
    free_trie(root);

    return 0;
}