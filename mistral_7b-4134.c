//MISTRAL-7B DATASET v1.0 Category: Linked list operations ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int keyA, keyB, keyC;
    struct Node* next;
} Node;

Node* createNode(int keyA, int keyB, int keyC) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->keyA = keyA;
    newNode->keyB = keyB;
    newNode->keyC = keyC;
    newNode->next = NULL;
    return newNode;
}

Node* insertNode(Node* head, int keyA, int keyB, int keyC) {
    Node* newNode = createNode(keyA, keyB, keyC);
    Node* current = head;

    if (head == NULL) {
        head = newNode;
    } else {
        while (current->next != NULL && current->next->keyA < newNode->keyA) {
            current = current->next;
        }

        if (current->next == NULL || current->next->keyA >= newNode->keyA) {
            newNode->next = current->next;
            current->next = newNode;
        } else {
            Node* temp = current->next;
            current->next = newNode;
            newNode->next = temp;
        }
    }

    return head;
}

Node* deleteNode(Node* head, int keyA, int keyB, int keyC) {
    Node* current = head;
    Node* previous = NULL;

    while (current != NULL) {
        if (current->keyA == keyA && current->keyB == keyB && current->keyC == keyC) {
            if (previous == NULL) {
                head = current->next;
            } else {
                previous->next = current->next;
            }

            free(current);
            break;
        }

        previous = current;
        current = current->next;
    }

    return head;
}

void printList(Node* head) {
    Node* current = head;

    while (current != NULL) {
        printf("Key A: %d, Key B: %d, Key C: %d -> ", current->keyA, current->keyB, current->keyC);
        current = current->next;
    }

    printf("NULL\n");
}

int main() {
    Node* head = NULL;

    head = insertNode(head, 3, 2, 1);
    head = insertNode(head, 5, 4, 2);
    head = insertNode(head, 1, 1, 1);
    head = insertNode(head, 2, 2, 3);
    head = insertNode(head, 5, 5, 5);

    printf("Initial List: ");
    printList(head);

    head = deleteNode(head, 1, 1, 1);
    printf("Deleted Node with keyA: 1, keyB: 1, keyC: 1 -> ");
    printList(head);

    head = deleteNode(head, 5, 5, 5);
    printf("Deleted Node with keyA: 5, keyB: 5, keyC: 5 -> ");
    printList(head);

    return 0;
}