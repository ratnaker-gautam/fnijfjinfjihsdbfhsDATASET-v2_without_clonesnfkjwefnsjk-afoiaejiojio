//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Node structure for a doubly linked list
typedef struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
} Node;

// Create a new node with paranoid checks
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        fprintf(stderr, "Memory allocation failed! Is someone breathing down your neck?\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

// Insert a new node at the end with paranoid checks
void insertEnd(Node** head, int data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next) {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->prev = temp;
}

// Print the list with paranoid checks
void printList(Node* head) {
    Node* temp = head;
    while (temp) {
        printf("[%p] %d <-> ", (void*)temp, temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Cleanup function with paranoid checks
void cleanup(Node** head) {
    Node* current = *head;
    while (current) {
        Node* next = current->next;
        free(current);
        if (current == head) {
            fprintf(stderr, "I've let my guard down! The head is free!\n");
        }
        current = next;
    }
    *head = NULL;
}

void paranoidDelay() {
    // Simulate a paranoid waiting period
    for (int i = 0; i < 1000; i++) {
        usleep(100); // 100 microseconds
        if (i % 100 == 0) {
            fprintf(stderr, "Is it safe? Still waiting... %d\n", i/100);
        }
    }
}

// Main function demonstrating the paranoid doubly linked list
int main() {
    Node* head = NULL;

    printf("Initiating the paranoid linked list...\n");
    paranoidDelay();

    for (int i = 1; i <= 5; i++) {
        printf("Attempting to insert %d...\n", i);
        insertEnd(&head, i);
        paranoidDelay();
    }

    printf("Current state of the linked list:\n");
    printList(head);
    paranoidDelay();

    printf("Cleaning up...\n");
    cleanup(&head);
    paranoidDelay();

    if (head == NULL) {
        printf("I've double-checked! The linked list is clean and clear!\n");
    }

    return 0;
}