//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024

struct node {
    char data[10];
    struct node *next;
};

struct queue {
    struct node *head;
    struct node *tail;
};

void compress(struct queue *q, char *data) {
    int i, j, k, len = strlen(data);
    struct node *new_node, *current = NULL;

    // Create a new node for the first character of the input string
    new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data[0] = data[0];
    new_node->next = NULL;

    // Create a queue to store the compressed data
    q->head = new_node;
    q->tail = new_node;

    // Iterate through the input string and add each character to the queue
    for (i = 1; i < len; i++) {
        // Check if the current character is a repetition of a previous character
        for (j = 0; j < i; j++) {
            if (data[i] == data[j]) {
                // If it is, create a new node for the repetition
                new_node = (struct node *)malloc(sizeof(struct node));
                new_node->data[0] = data[i];
                new_node->next = current;
                current = new_node;
                break;
            }
        }
        // If the current character is not a repetition, add it to the end of the queue
        if (current == NULL) {
            new_node = (struct node *)malloc(sizeof(struct node));
            new_node->data[0] = data[i];
            new_node->next = NULL;
            q->tail->next = new_node;
            q->tail = new_node;
        } else {
            current->next = (struct node *)malloc(sizeof(struct node));
            current = current->next;
            current->data[0] = data[i];
            current->next = NULL;
        }
    }

    // If the current character is not a repetition, add it to the end of the queue
    if (current == NULL) {
        new_node = (struct node *)malloc(sizeof(struct node));
        new_node->data[0] = data[i];
        new_node->next = NULL;
        q->tail->next = new_node;
        q->tail = new_node;
    }

    // Free the memory allocated for the queue
    free(q->head);
    q->head = NULL;
    q->tail = NULL;
}

int main() {
    char input[] = "Hello World";
    struct queue q;

    // Compress the input string
    compress(&q, input);

    // Print the compressed string
    struct node *current = q.head;
    while (current != NULL) {
        printf("%c", current->data[0]);
        current = current->next;
    }

    return 0;
}