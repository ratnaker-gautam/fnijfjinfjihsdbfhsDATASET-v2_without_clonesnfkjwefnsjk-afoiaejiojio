//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_BAGGAGE 50
#define MAX_QUEUE 10

typedef struct {
    char name[50];
    int id;
} Baggage;

typedef struct Node {
    Baggage data;
    struct Node *next;
} Node;

Node* createNode(Baggage data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void enqueue(Node** head, Baggage data) {
    Node* newNode = createNode(data);
    Node* current = *head;

    if (*head == NULL) {
        *head = newNode;
        return;
    }

    while (current->next != NULL) {
        current = current->next;
    }

    current->next = newNode;
}

Baggage dequeue(Node** head) {
    Node* first = *head;
    Baggage data = first->data;
    *head = first->next;
    free(first);
    return data;
}

bool isEmpty(Node** head) {
    return *head == NULL;
}

void printQueue(Node* head) {
    Node* current = head;

    while (current != NULL) {
        printf("ID: %d, Name: %s\n", current->data.id, current->data.name);
        current = current->next;
    }
}

int main() {
    Node* baggageQueue = NULL;

    // Simulate arrival of baggage
    for (int i = 0; i < 15; i++) {
        Baggage newBaggage = {""};
        strcpy(newBaggage.name, "Passenger_Name_");
        newBaggage.id = i + 1;

        enqueue(&baggageQueue, newBaggage);
    }

    // Simulate baggage handling
    printf("Initial queue:\n");
    printQueue(baggageQueue);

    for (int i = 0; i < 10; i++) {
        if (!isEmpty(&baggageQueue)) {
            Baggage baggage = dequeue(&baggageQueue);
            printf("Handled baggage: ID: %d, Name: %s\n", baggage.id, baggage.name);
        }
    }

    // Simulate remaining baggage
    printf("Final queue:\n");
    printQueue(baggageQueue);

    return 0;
}