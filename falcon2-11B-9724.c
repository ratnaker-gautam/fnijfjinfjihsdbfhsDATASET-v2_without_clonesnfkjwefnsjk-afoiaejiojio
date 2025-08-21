//Falcon2-11B DATASET v1.0 Category: Linked list operations ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createList(int data) {
    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Error: Failed to allocate memory.\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertAtBeginning(struct Node** head, int data) {
    if (*head == NULL) {
        *head = createList(data);
        return;
    }
    struct Node* newNode = createList(data);
    newNode->next = *head;
    *head = newNode;
}

void insertAtEnd(struct Node** head, int data) {
    if (*head == NULL) {
        *head = createList(data);
        return;
    }
    struct Node* current = *head;
    while (current->next!= NULL) {
        current = current->next;
    }
    struct Node* newNode = createList(data);
    current->next = newNode;
}

void deleteFromHead(struct Node** head) {
    if (*head == NULL) {
        printf("Error: The list is empty.\n");
        return;
    }
    *head = (*head)->next;
    free(*head);
    *head = NULL;
}

void deleteFromEnd(struct Node** head) {
    if (*head == NULL) {
        printf("Error: The list is empty.\n");
        return;
    }
    struct Node* current = *head;
    while (current->next->next!= NULL) {
        current = current->next;
    }
    free(current->next);
    current->next = NULL;
}

void printList(struct Node* head) {
    if (head == NULL) {
        printf("Error: The list is empty.\n");
        return;
    }
    struct Node* current = head;
    while (current!= NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    struct Node* head = NULL;
    insertAtBeginning(&head, 1);
    insertAtBeginning(&head, 2);
    insertAtBeginning(&head, 3);
    insertAtEnd(&head, 4);
    insertAtEnd(&head, 5);
    insertAtEnd(&head, 6);
    printf("Linked List: ");
    printList(head);
    printf("\n");
    deleteFromHead(&head);
    printf("Linked List after deleting from the head: ");
    printList(head);
    printf("\n");
    deleteFromEnd(&head);
    printf("Linked List after deleting from the end: ");
    printList(head);
    printf("\n");
    return 0;
}