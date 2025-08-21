//Gemma-7B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MOD 23

typedef struct Node {
    int data;
    struct Node* next;
} Node;

int main() {
    Node* head = NULL;
    head = insertAtTail(&head, 10);
    head = insertAtTail(&head, 20);
    head = insertAtTail(&head, 30);
    head = insertAtTail(&head, 40);

    encrypt(&head);
    decrypt(&head);

    return 0;
}

void insertAtTail(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
        *head = newNode;
    }

    return;
}

void encrypt(Node* head) {
    for (Node* current = head; current; current = current->next) {
        current->data = (current->data + MOD) % MOD;
    }
}

void decrypt(Node* head) {
    for (Node* current = head; current; current = current->next) {
        current->data = (current->data - MOD) % MOD;
    }
}