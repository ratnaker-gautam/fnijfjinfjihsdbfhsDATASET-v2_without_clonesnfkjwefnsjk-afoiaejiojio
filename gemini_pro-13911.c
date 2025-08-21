//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node;

node *head = NULL;

int main() {
    char *text = "This is a sample text to demonstrate the word frequency counter. The text contains multiple sentences and words to showcase the functionality of the program.";
    char *token;
    char *delims = " .,:;!?";

    token = strtok(text, delims);
    while (token != NULL) {
        node *curr = head;
        while (curr != NULL) {
            if (strcmp(curr->word, token) == 0) {
                curr->count++;
                break;
            }
            curr = curr->next;
        }
        if (curr == NULL) {
            node *new_node = malloc(sizeof(node));
            new_node->word = strdup(token);
            new_node->count = 1;
            new_node->next = NULL;
            if (head == NULL) {
                head = new_node;
            } else {
                node *tmp = head;
                while (tmp->next != NULL) {
                    tmp = tmp->next;
                }
                tmp->next = new_node;
            }
        }
        token = strtok(NULL, delims);
    }

    node *tmp = head;
    while (tmp != NULL) {
        printf("%s: %d\n", tmp->word, tmp->count);
        tmp = tmp->next;
    }

    return 0;
}