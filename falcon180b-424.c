//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000

// Node structure for linked list
typedef struct node {
    char *data;
    struct node *next;
} Node;

// Function prototypes
Node *createNode(char *data);
void addNode(Node **head, char *data);
void printList(Node *head);
void freeList(Node *head);

// Main function
int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    Node *head = NULL;

    // Open input file
    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    // Read each line from input file
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        // Remove newline character from end of line
        line[strcspn(line, "\n")] = '\0';

        // Tokenize line into words
        token = strtok(line, " ");
        while (token!= NULL) {
            // Add each word to linked list
            addNode(&head, token);
            token = strtok(NULL, " ");
        }
    }

    // Close input file
    fclose(fp);

    // Print contents of linked list
    printf("Resume Contents:\n");
    printList(head);

    // Free memory used by linked list
    freeList(head);

    return 0;
}

// Function to create a new node with given data
Node *createNode(char *data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Error: Unable to allocate memory for new node.\n");
        exit(1);
    }
    newNode->data = strdup(data);
    newNode->next = NULL;
    return newNode;
}

// Function to add a new node to the end of the list
void addNode(Node **head, char *data) {
    Node *newNode = createNode(data);
    Node *temp = *head;

    // If list is empty, set new node as head
    if (*head == NULL) {
        newNode->next = NULL;
        *head = newNode;
        return;
    }

    // Traverse to end of list and add new node
    while (temp->next!= NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Function to print the contents of the list
void printList(Node *head) {
    Node *temp = head;
    while (temp!= NULL) {
        printf("%s ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

// Function to free memory used by the list
void freeList(Node *head) {
    Node *temp = head;
    while (temp!= NULL) {
        free(temp->data);
        temp = temp->next;
    }
    free(head);
}