//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A node in the word frequency list
typedef struct word_node {
    char* word;
    int frequency;
    struct word_node* next;
} word_node;

// The head of the word frequency list
word_node* head = NULL;

// Add a word to the word frequency list
void add_word(char* word) {
    // Check if the word is already in the list
    word_node* current = head;
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            current->frequency++;
            return;
        }
        current = current->next;
    }

    // Create a new node for the word
    word_node* new_node = malloc(sizeof(word_node));
    new_node->word = strdup(word);
    new_node->frequency = 1;
    new_node->next = NULL;

    // Add the new node to the list
    if (head == NULL) {
        head = new_node;
    } else {
        new_node->next = head;
        head = new_node;
    }
}

// Print the word frequency list
void print_list() {
    word_node* current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->frequency);
        current = current->next;
    }
}

// Free the memory used by the word frequency list
void free_list() {
    word_node* current = head;
    while (current != NULL) {
        word_node* next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
    head = NULL;
}

// The main function
int main() {
    // Read the input text
    char* text = NULL;
    size_t len = 0;
    getline(&text, &len, stdin);

    // Tokenize the text into words
    char* token = strtok(text, " \n\t.,:;?!");
    while (token != NULL) {
        add_word(token);
        token = strtok(NULL, " \n\t.,:;?!");
    }

    // Print the word frequency list
    print_list();

    // Free the memory used by the input text
    free(text);

    // Free the memory used by the word frequency list
    free_list();

    return 0;
}