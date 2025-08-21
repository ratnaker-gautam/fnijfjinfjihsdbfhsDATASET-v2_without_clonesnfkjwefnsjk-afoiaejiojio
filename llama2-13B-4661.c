//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define MAP_SIZE 256

typedef struct node {
    char value;
    struct node *next;
} node_t;

node_t *create_node(char value) {
    node_t *node = (node_t *)malloc(sizeof(node_t));
    node->value = value;
    node->next = NULL;
    return node;
}

void insert_node(node_t **head, char value) {
    node_t *new_node = create_node(value);
    if (*head == NULL) {
        *head = new_node;
    } else {
        (*head)->next = new_node;
    }
    (*head) = new_node;
}

void compress(char *input, int len) {
    node_t *head = NULL;
    int i, j, k, map[MAP_SIZE];

    // Create a mapping of repeated characters
    for (i = 0; i < MAP_SIZE; i++) {
        map[i] = 0;
    }

    for (i = 0; i < len; i++) {
        char c = input[i];
        if (map[c] == 0) {
            map[c] = 1;
            insert_node(&head, c);
        }
    }

    // Compress the input string
    for (i = 0; i < len; i++) {
        char c = input[i];
        if (map[c] != 0) {
            // If the character is repeated, use a reference to the previous occurrence
            if (i > 0 && input[i - 1] == c) {
                input[i] = '*';
            } else {
                // Otherwise, insert the character as a new node
                insert_node(&head, c);
            }
        } else {
            input[i] = c;
        }
    }

    // Print the compressed string
    for (i = 0; i < len; i++) {
        printf("%c", input[i]);
    }
}

int main() {
    char input[] = "Hello World! How are you?";
    int len = strlen(input);
    compress(input, len);
    return 0;
}