//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The Tower of Babel, where words are born
struct Node {
    char *word;
    int count;
    struct Node *next;
};

// The Oracle, who knows all the words
struct Node *root = NULL;

// The Sorcerer, who conjures words from the void
struct Node *create_node(char *word) {
    struct Node *new_node = malloc(sizeof(struct Node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

// The Alchemist, who transforms words into numbers
int count_words(char *text) {
    char *word = strtok(text, " ");
    while (word != NULL) {
        struct Node *current = root;
        while (current != NULL) {
            if (strcmp(current->word, word) == 0) {
                current->count++;
                break;
            }
            current = current->next;
        }
        if (current == NULL) {
            struct Node *new_node = create_node(word);
            new_node->next = root;
            root = new_node;
        }
        word = strtok(NULL, " ");
    }
    int total_words = 0;
    struct Node *current = root;
    while (current != NULL) {
        total_words += current->count;
        current = current->next;
    }
    return total_words;
}

// The Messenger, who delivers the count
int main() {
    char *text = "Abracadabra, the magic word\n"
                  "Abracadabra, it's the magic word\n"
                  "Abracadabra, let the magic word\n"
                  "Abracadabra, make your dreams come true";
    int word_count = count_words(text);
    printf("The magic word 'Abracadabra' appears %d times in the text.\n", word_count);
    return 0;
}