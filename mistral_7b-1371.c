//MISTRAL-7B DATASET v1.0 Category: Linked list operations ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    void *next;
} Node;

Node *head = NULL;

void push(int data) {
    Node *newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = head;
    head = newNode;
}

void pop() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    Node *temp = head;
    head = head->next;
    free(temp);
}

void printList() {
    Node *current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void insertAfter(Node *prevNode, int newData) {
    if (prevNode == NULL) {
        printf("The given previous node cannot be NULL.\n");
        return;
    }

    Node *newNode = malloc(sizeof(Node));
    newNode->data = newData;
    newNode->next = prevNode->next;
    prevNode->next = newNode;
}

void deleteNode(int key) {
    Node *temp = head, *prev;

    if (temp != NULL && temp->data == key) {
        head = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return;

    prev->next = temp->next;
    free(temp);
}

int main() {
    push(10);
    push(20);
    push(30);

    printList();

    insertAfter(head, 5);
    printList();

    deleteNode(5);
    printList();

    deleteNode(30);
    printList();

    pop();
    printList();

    return 0;
}