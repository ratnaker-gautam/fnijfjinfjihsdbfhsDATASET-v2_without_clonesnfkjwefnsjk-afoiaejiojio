//Falcon-180B DATASET v1.0 Category: Linked list operations ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node* next;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory error\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

Node* insertNode(Node* head, int data) {
    Node* newNode = createNode(data);
    if (!newNode)
        return head;
    if (!head)
        return newNode;
    Node* temp = head;
    while (temp->next)
        temp = temp->next;
    temp->next = newNode;
    return head;
}

Node* deleteNode(Node* head, int data) {
    Node* temp = head;
    Node* prev = NULL;
    while (temp!= NULL && temp->data!= data) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
        return head;
    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;
    free(temp);
    return head;
}

void printList(Node* head) {
    Node* temp = head;
    while (temp!= NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    Node* head = NULL;
    head = insertNode(head, 5);
    head = insertNode(head, 10);
    head = insertNode(head, 15);
    head = insertNode(head, 20);
    head = insertNode(head, 25);
    printList(head);
    head = deleteNode(head, 10);
    printList(head);
    head = deleteNode(head, 5);
    printList(head);
    head = deleteNode(head, 15);
    printList(head);
    head = deleteNode(head, 25);
    printList(head);
    head = deleteNode(head, 20);
    printList(head);
    return 0;
}