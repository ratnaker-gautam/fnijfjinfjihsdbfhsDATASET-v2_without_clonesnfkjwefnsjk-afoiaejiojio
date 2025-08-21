//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_SIZE 100

typedef struct node {
    char word[MAX_WORD_SIZE + 1];
    int count;
    struct node *next;
} node;

node *head = NULL;

void insert_word(char *word) {
    node *new_node = malloc(sizeof(node));
    if (new_node == NULL) {
        fprintf(stderr, "Error allocating memory!\n");
        exit(1);
    }
    strcpy(new_node->word, word);
    new_node->count = 1;
    new_node->next = head;
    head = new_node;
}

void count_words(char *text) {
    char *word = strtok(text, " ");
    while (word != NULL) {
        node *current_node = head;
        while (current_node != NULL) {
            if (strcmp(current_node->word, word) == 0) {
                current_node->count++;
                break;
            }
            current_node = current_node->next;
        }
        if (current_node == NULL) {
            insert_word(word);
        }
        word = strtok(NULL, " ");
    }
}

void print_word_counts() {
    node *current_node = head;
    while (current_node != NULL) {
        printf("%s: %d\n", current_node->word, current_node->count);
        current_node = current_node->next;
    }
}

int main() {
    char text[] = "This is a sample text with some words that are repeated.";
    count_words(text);
    print_word_counts();
    return 0;
}