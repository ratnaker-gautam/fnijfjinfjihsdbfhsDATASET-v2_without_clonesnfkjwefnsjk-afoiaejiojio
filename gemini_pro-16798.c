//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node;

int main() {
    char *text = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";
    char *words[100];
    int nwords = 0;
    char *token = strtok(text, " ");
    while (token != NULL) {
        words[nwords++] = token;
        token = strtok(NULL, " ");
    }

    node *head = NULL;
    for (int i = 0; i < nwords; i++) {
        node *new_node = (node *)malloc(sizeof(node));
        new_node->word = words[i];
        new_node->count = 1;
        new_node->next = head;
        head = new_node;
    }

    node *current = head;
    while (current != NULL) {
        node *next = current->next;
        while (next != NULL) {
            if (strcmp(current->word, next->word) == 0) {
                current->count++;
                next = next->next;
            } else {
                next = next->next;
            }
        }
        current = current->next;
    }

    current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }

    return 0;
}