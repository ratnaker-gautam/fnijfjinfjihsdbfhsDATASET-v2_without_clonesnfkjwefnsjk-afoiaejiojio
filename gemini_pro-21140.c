//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_WORDS 1000

typedef struct word_node {
    char *word;
    int count;
    struct word_node *next;
} word_node;

word_node *head = NULL;

void add_word(char *word) {
    word_node *new_node = malloc(sizeof(word_node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = head;
    head = new_node;
}

void count_words(char *text) {
    char *token = strtok(text, " ,.-!?;:\n\r\t");
    while (token != NULL) {
        token = tolower(token);
        add_word(token);
        token = strtok(NULL, " ,.-!?;:\n\r\t");
    }
}

void print_words() {
    word_node *current_node = head;
    while (current_node != NULL) {
        printf("%s: %d\n", current_node->word, current_node->count);
        current_node = current_node->next;
    }
}

void free_words() {
    word_node *current_node = head;
    while (current_node != NULL) {
        word_node *next_node = current_node->next;
        free(current_node->word);
        free(current_node);
        current_node = next_node;
    }
}

int main() {
    char text[] = "This is a sample text to count the frequency of words. This text contains multiple sentences and words. The words are separated by spaces, commas, and periods. The text also contains punctuation marks such as exclamation points, question marks, and colons. The text is in lowercase to make the word counting process case-insensitive.";
    count_words(text);
    print_words();
    free_words();
    return 0;
}