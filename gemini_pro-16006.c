//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char *word;
    int count;
    struct Node *next;
} Node;

Node *head = NULL;

void add_word(char *word) {
    Node *new_node = malloc(sizeof(Node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
    } else {
        Node *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void increment_count(char *word) {
    Node *current = head;
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            current->count++;
            break;
        }
        current = current->next;
    }
}

void print_word_counts() {
    Node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

int main() {
    char *text = "This is a sample text to count the word frequencies. This is a sample text to count the word frequencies. This is a sample text to count the word frequencies.";

    char *token = strtok(text, " ");
    while (token != NULL) {
        add_word(token);
        token = strtok(NULL, " ");
    }

    char *token2 = strtok(text, " ");
    while (token2 != NULL) {
        increment_count(token2);
        token2 = strtok(NULL, " ");
    }

    print_word_counts();

    return 0;
}