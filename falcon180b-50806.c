//Falcon-180B DATASET v1.0 Category: Linked list operations ; Style: genious
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;
} Node;

Node *createNode(int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory error\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

Node *insertNode(Node *head, int data) {
    Node *newNode = createNode(data);
    if (!head) {
        head = newNode;
        return head;
    }
    Node *temp = head;
    while (temp->next) {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

Node *deleteNode(Node *head, int data) {
    Node *temp = head;
    Node *prev = NULL;
    while (temp && temp->data!= data) {
        prev = temp;
        temp = temp->next;
    }
    if (!temp) {
        printf("Element not found\n");
        return head;
    }
    if (prev) {
        prev->next = temp->next;
    } else {
        head = temp->next;
    }
    free(temp);
    return head;
}

void displayList(Node *head) {
    Node *temp = head;
    while (temp) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    Node *head = NULL;
    head = insertNode(head, 1);
    head = insertNode(head, 2);
    head = insertNode(head, 3);
    head = insertNode(head, 4);
    displayList(head);
    head = deleteNode(head, 2);
    displayList(head);
    head = deleteNode(head, 1);
    displayList(head);
    head = deleteNode(head, 4);
    displayList(head);
    head = deleteNode(head, 3);
    displayList(head);
    return 0;
}