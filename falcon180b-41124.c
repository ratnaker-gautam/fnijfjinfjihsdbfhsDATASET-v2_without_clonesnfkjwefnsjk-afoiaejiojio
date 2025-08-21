//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

// Node structure for linked list
typedef struct node {
    char *key;
    char *value;
    struct node *next;
} Node;

// Function to create a new node
Node* create_node(char *key, char *value) {
    Node *node = (Node*) malloc(sizeof(Node));
    node->key = strdup(key);
    node->value = strdup(value);
    node->next = NULL;
    return node;
}

// Function to add a new key-value pair to the linked list
void add_pair(Node **head, char *key, char *value) {
    Node *new_node = create_node(key, value);
    Node *curr_node = *head;

    if (*head == NULL) {
        *head = new_node;
        return;
    }

    while (curr_node->next!= NULL && strcmp(curr_node->key, key) < 1) {
        curr_node = curr_node->next;
    }

    new_node->next = curr_node->next;
    curr_node->next = new_node;
}

// Function to search for a key in the linked list
Node* search_key(Node *head, char *key) {
    Node *curr_node = head;

    while (curr_node!= NULL && strcmp(curr_node->key, key) < 1) {
        curr_node = curr_node->next;
    }

    return curr_node;
}

// Function to print the metadata in a human-readable format
void print_metadata(Node *head) {
    Node *curr_node = head;

    while (curr_node!= NULL) {
        printf("%s: %s\n", curr_node->key, curr_node->value);
        curr_node = curr_node->next;
    }
}

// Main function
int main() {
    FILE *file;
    char line[MAX_SIZE];
    char *key, *value;
    Node *head = NULL;

    file = fopen("metadata.txt", "r");

    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    while (fgets(line, MAX_SIZE, file)!= NULL) {
        key = strtok(line, ":");
        value = strtok(NULL, "\n");

        if (key!= NULL && value!= NULL) {
            add_pair(&head, key, value);
        }
    }

    fclose(file);

    print_metadata(head);

    return 0;
}