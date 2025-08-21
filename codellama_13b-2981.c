//Code Llama-13B DATASET v1.0 Category: Text processing ; Style: decentralized
// Decentralized Text Processing Program in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent a node in the linked list
struct Node {
    char data;
    struct Node *next;
};

// Function to create a new node
struct Node* newNode(char data) {
    struct Node *node = (struct Node*) malloc(sizeof(struct Node));
    node->data = data;
    node->next = NULL;
    return node;
}

// Function to add a node to the end of the linked list
void addNode(struct Node **head, char data) {
    struct Node *node = newNode(data);
    if (*head == NULL) {
        *head = node;
    } else {
        struct Node *temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = node;
    }
}

// Function to print the linked list
void printList(struct Node *head) {
    while (head != NULL) {
        printf("%c", head->data);
        head = head->next;
    }
}

int main() {
    struct Node *head = NULL;
    char str[] = "Hello World";
    int i;
    for (i = 0; i < strlen(str); i++) {
        addNode(&head, str[i]);
    }
    printList(head);
    return 0;
}