//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void insertAtTail(Node** head, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

void scheduler(Node* readyQueue, Node* blockedQueue) {
    if (readyQueue->next == NULL) {
        return;
    }

    // Choose a random process from the ready queue
    int randIndex = rand() % readyQueue->next->next->data;
    Node* chosenProcess = readyQueue->next;

    // Move the chosen process to the blocked queue
    insertAtTail(blockedQueue, chosenProcess);
    chosenProcess->next = NULL;

    // Select the next process from the ready queue
    chosenProcess = readyQueue->next->next;
    insertAtTail(readyQueue, chosenProcess);
    chosenProcess->next = NULL;

    // Print the chosen process
    printf("Process %d is running.\n", chosenProcess->data);
}

int main() {
    Node* readyQueue = NULL;
    Node* blockedQueue = NULL;

    // Insert processes into the ready queue
    insertAtTail(&readyQueue, 1);
    insertAtTail(&readyQueue, 2);
    insertAtTail(&readyQueue, 3);
    insertAtTail(&readyQueue, 4);
    insertAtTail(&readyQueue, 5);

    // Schedule processes
    scheduler(readyQueue, blockedQueue);
    scheduler(readyQueue, blockedQueue);

    return 0;
}