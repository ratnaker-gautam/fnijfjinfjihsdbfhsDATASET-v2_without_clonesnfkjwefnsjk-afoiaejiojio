//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure representing a train car (passenger)
typedef struct Node {
    char passengerName[50];
    struct Node* next;
} Node;

// Function to create a new node (train car)
Node* createNode(const char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    strncpy(newNode->passengerName, name, sizeof(newNode->passengerName) - 1);
    newNode->passengerName[sizeof(newNode->passengerName) - 1] = '\0'; // Ensuring null termination
    newNode->next = NULL;
    return newNode;
}

// Function to add a passenger to the train (linked list)
void addPassenger(Node** head, const char* name) {
    Node* newNode = createNode(name);
    if (*head == NULL) {
        *head = newNode; // If train is empty, this becomes the first car
    } else {
        Node* current = *head;
        while (current->next != NULL) {
            current = current->next; // Traverse to the end of the train
        }
        current->next = newNode; // Add new car at the end
    }
    printf("Welcome aboard, %s!\n", name);
}

// Function to remove a passenger from the train
void removePassenger(Node** head, const char* name) {
    if (*head == NULL) {
        printf("No passengers aboard the train!\n");
        return;
    }

    Node* current = *head;
    Node* previous = NULL;

    while (current != NULL && strcmp(current->passengerName, name) != 0) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("No passenger named %s on the train!\n", name);
        return;
    }

    if (previous == NULL) {
        *head = current->next; // First car removal
    } else {
        previous->next = current->next; // Middle or last car removal
    }
    printf("Goodbye, %s! We hope you had a pleasant journey!\n", current->passengerName);
    free(current); // Free the memory
}

// Function to display all passengers on the train
void displayTrain(Node* head) {
    if (head == NULL) {
        printf("The train is empty, no passengers aboard!\n");
        return;
    }

    printf("Current passengers on the train:\n");
    Node* current = head;
    while (current != NULL) {
        printf("- %s\n", current->passengerName);
        current = current->next;
    }
}

int main() {
    Node* train = NULL;// Head of the train

    // Simulate operations
    addPassenger(&train, "Alice");
    addPassenger(&train, "Bob");
    addPassenger(&train, "Charlie");

    displayTrain(train);

    removePassenger(&train, "Bob");

    displayTrain(train);

    removePassenger(&train, "Eve"); // Attempt to remove a non-existent passenger
    removePassenger(&train, "Alice");
    removePassenger(&train, "Charlie");

    displayTrain(train); // Train should be empty now

    return 0;
}