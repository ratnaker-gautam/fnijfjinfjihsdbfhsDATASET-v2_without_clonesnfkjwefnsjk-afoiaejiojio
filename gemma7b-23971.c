//Gemma-7B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MOD 211

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void generatePrime(Node* head) {
    int i = 2;
    while (head->next) {
        while (i * i <= head->next->data) {
            insertPrime(head, i);
            i++;
        }
        i++;
    }
}

void insertPrime(Node* head, int num) {
    struct Node* newNode = malloc(sizeof(struct Node));
    newNode->data = num;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }
}

int main() {
    Node* head = malloc(sizeof(struct Node));
    head->data = 0;
    head->next = NULL;

    generatePrime(head);

    printf("Primes generated:\n");
    Node* current = head->next;
    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }

    return 0;
}