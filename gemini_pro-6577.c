//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 50

// Create a hash table to store the dictionary
typedef struct node {
    char* word;
    struct node* next;
} node;

node* hash_table[26];

// Initialize the hash table
void init_hash_table() {
    for (int i = 0; i < 26; i++) {
        hash_table[i] = NULL;
    }
}

// Insert a word into the hash table
void insert_word(char* word) {
    int index = tolower(word[0]) - 'a';
    node* new_node = malloc(sizeof(node));
    new_node->word = word;
    new_node->next = hash_table[index];
    hash_table[index] = new_node;
}

// Check if a word is in the dictionary
int is_word_in_dictionary(char* word) {
    int index = tolower(word[0]) - 'a';
    node* curr = hash_table[index];
    while (curr != NULL) {
        if (strcmp(curr->word, word) == 0) {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

// Spell check a document
void spell_check(char* document) {
    // Tokenize the document into words
    char* token = strtok(document, " ");
    while (token != NULL) {
        // Check if the word is in the dictionary
        if (!is_word_in_dictionary(token)) {
            printf("%s is not in the dictionary.\n", token);
        }
        // Get the next token
        token = strtok(NULL, " ");
    }
}

// Load the dictionary from a file
void load_dictionary(char* filename) {
    // Open the file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s.\n", filename);
        return;
    }
    // Read each line from the file
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)) {
        // Remove the newline character from the line
        line[strlen(line) - 1] = '\0';
        // Insert the word into the hash table
        insert_word(line);
    }
    // Close the file
    fclose(file);
}

// Main function
int main() {
    // Initialize the hash table
    init_hash_table();

    // Load the dictionary from a file
    load_dictionary("dictionary.txt");

    // Get the document to spell check from the user
    char document[1000];
    printf("Enter the document to spell check:\n");
    gets(document);

    // Spell check the document
    spell_check(document);

    return 0;
}