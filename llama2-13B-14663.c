//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define MAX_REPEAT 8

struct node {
    char *data;
    struct node *next;
};

void compress(struct node **head_ref) {
    struct node *head = *head_ref;
    struct node *current = head;
    struct node *prev = NULL;
    int repeat = 0;

    while (current != NULL) {
        if (repeat >= MAX_REPEAT) {
            repeat = 0;
            current = current->next;
            continue;
        }

        if (strlen(current->data) > repeat) {
            repeat++;
            current->data[repeat] = 0;
            prev = current;
            current = current->next;
            continue;
        }

        prev->next = current->next;
        current->next = NULL;
        current = prev;
    }

    *head_ref = head;
}

int main() {
    struct node *head = NULL;
    char str[] = "The quick brown fox jumps over the lazy dog";

    // Add elements to the list
    for (int i = 0; i < strlen(str); i++) {
        struct node *new_node = (struct node *)malloc(sizeof(struct node));
        new_node->data = (char *)malloc(sizeof(char) * (i + 1));
        strcpy(new_node->data, str + i);
        new_node->next = head;
        head = new_node;
    }

    // Compress the list
    compress(&head);

    // Print the compressed list
    for (struct node *current = head; current != NULL; current = current->next) {
        printf("%s\n", current->data);
    }

    return 0;
}