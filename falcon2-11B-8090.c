//Falcon2-11B DATASET v1.0 Category: Searching algorithm ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct node {
    int data;
    struct node *next;
} node;

node* createNode(int data) {
    node* newNode = (node*)malloc(sizeof(node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insert(node** head, int data) {
    if (*head == NULL) {
        *head = createNode(data);
        return;
    }
    node* temp = *head;
    while (temp->next!= NULL) {
        temp = temp->next;
    }
    temp->next = createNode(data);
}

void display(node* head) {
    if (head == NULL) {
        printf("Linked list is empty\n");
        return;
    }
    printf("Linked list elements are: ");
    while (head!= NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

int main() {
    node* head = NULL;
    insert(&head, 1);
    insert(&head, 2);
    insert(&head, 3);
    insert(&head, 4);
    insert(&head, 5);
    insert(&head, 6);
    insert(&head, 7);
    insert(&head, 8);
    insert(&head, 9);
    insert(&head, 10);
    display(head);

    int search_element = 6;
    node* temp = head;
    while (temp!= NULL) {
        if (temp->data == search_element) {
            printf("Element found at index %d\n", (temp - head));
            break;
        }
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Element not found in the linked list\n");
    }

    return 0;
}