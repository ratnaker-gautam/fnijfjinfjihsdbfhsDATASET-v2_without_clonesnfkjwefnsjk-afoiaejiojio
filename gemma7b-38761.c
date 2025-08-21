//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 20

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void insertAtTail(Node* head, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }
}

void printList(Node* head) {
    Node* current = head;
    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    Node* head = NULL;

    // Insert some data into the linked list
    insertAtTail(head, 10);
    insertAtTail(head, 20);
    insertAtTail(head, 30);
    insertAtTail(head, 40);

    // Print the data in the linked list
    printList(head);

    // Shuffle the data in the linked list
    shuffle(head);

    // Print the data in the linked list after shuffling
    printList(head);

    return 0;
}

void shuffle(Node* head) {
    srand(time(NULL));

    for (Node* current = head; current; current = current->next) {
        int r = rand() % MAX_SIZE;
        int temp = current->data;
        current->data = head->data;
        head->data = temp;
    }
}