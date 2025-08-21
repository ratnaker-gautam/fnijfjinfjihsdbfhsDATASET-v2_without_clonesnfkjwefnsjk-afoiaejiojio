//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure for the doubly linked list
typedef struct node {
    char* date;
    char* time;
    char* description;
    struct node* next;
    struct node* prev;
} Node;

// Function to create a new node
Node* createNode(char* date, char* time, char* description) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        perror("malloc");
        exit(1);
    }
    newNode->date = strdup(date);
    newNode->time = strdup(time);
    newNode->description = strdup(description);
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

// Function to add a node to the list
void addToList(Node** head, Node* newNode) {
    newNode->next = (*head);
    if (*head!= NULL) {
        (*head)->prev = newNode;
    }
    *head = newNode;
}

// Function to remove a node from the list
void removeFromList(Node** head, Node* nodeToRemove) {
    if (nodeToRemove->prev!= NULL) {
        nodeToRemove->prev->next = nodeToRemove->next;
    } else {
        (*head) = nodeToRemove->next;
    }
    if (nodeToRemove->next!= NULL) {
        nodeToRemove->next->prev = nodeToRemove->prev;
    }
    free(nodeToRemove);
}

// Function to print all appointments in the list
void printList(Node* head) {
    while (head!= NULL) {
        printf("%s - %s - %s\n", head->date, head->time, head->description);
        head = head->next;
    }
}

int main() {
    Node* head = NULL;

    // Add appointments to the list
    addToList(&head, createNode("2022-01-01", "09:00", "Meeting with John Doe"));
    addToList(&head, createNode("2022-01-02", "10:00", "Lunch with Jane Smith"));
    addToList(&head, createNode("2022-01-03", "11:00", "Dentist appointment"));

    // Print all appointments
    printf("Appointments:\n");
    printList(head);

    // Remove an appointment
    Node* nodeToRemove = head->next;
    removeFromList(&head, nodeToRemove);

    // Print updated list
    printf("Updated appointments:\n");
    printList(head);

    // Free memory
    while (head!= NULL) {
        Node* nodeToFree = head;
        head = head->next;
        free(nodeToFree);
    }

    return 0;
}