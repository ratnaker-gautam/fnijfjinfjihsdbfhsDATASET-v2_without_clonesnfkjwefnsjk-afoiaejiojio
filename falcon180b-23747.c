//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Node structure definition
typedef struct node {
    char *word;
    int count;
    struct node *next;
} Node;

// Function prototypes
Node *createNode(char *word);
void addWord(Node **head, char *word);
void printList(Node *node);
void freeList(Node *node);

// Main function
int main() {
    FILE *fp;
    char line[1024];
    char *token;
    Node *head = NULL;

    // Open input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    // Read each line and parse words
    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            addWord(&head, token);
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Print word frequency list
    printf("Word frequency list:\n");
    printList(head);

    // Free memory and close input file
    freeList(head);
    fclose(fp);

    return 0;
}

// Create a new node with the given word
Node *createNode(char *word) {
    Node *node = (Node *) malloc(sizeof(Node));
    node->word = strdup(word);
    node->count = 1;
    node->next = NULL;
    return node;
}

// Add a word to the list, creating a new node if necessary
void addWord(Node **head, char *word) {
    Node *node = *head;
    while (node!= NULL) {
        if (strcmp(node->word, word) == 0) {
            node->count++;
            return;
        }
        node = node->next;
    }
    node = createNode(word);
    node->next = *head;
    *head = node;
}

// Print the word frequency list
void printList(Node *node) {
    while (node!= NULL) {
        printf("%s: %d\n", node->word, node->count);
        node = node->next;
    }
}

// Free memory used by the word frequency list
void freeList(Node *node) {
    while (node!= NULL) {
        free(node->word);
        Node *temp = node;
        node = node->next;
        free(temp);
    }
}