//Gemma-7B DATASET v1.0 Category: System administration ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX_MEMORY 1024

typedef struct Node {
    int data;
    struct Node* next;
} Node;

int main() {
    Node* head = NULL;
    int option, data;

    // Menu loop
    while (1) {
        printf("\nSelect an option:");
        printf("\n1. Insert at the end\n");
        printf("2. Insert at the beginning\n");
        printf("3. Delete from the beginning\n");
        printf("4. Print the list\n");
        printf("5. Exit\n");

        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Enter data:");
                scanf("%d", &data);
                InsertAtEnd(&head, data);
                break;
            case 2:
                printf("Enter data:");
                scanf("%d", &data);
                InsertAtBeginning(&head, data);
                break;
            case 3:
                DeleteFromBeginning(&head);
                break;
            case 4:
                PrintList(head);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid option.\n");
        }
    }

    return 0;
}

void InsertAtEnd(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

void InsertAtBeginning(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        newNode->next = *head;
        *head = newNode;
    }
}

void DeleteFromBeginning(Node** head) {
    if (*head != NULL) {
        Node* temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

void PrintList(Node* head) {
    while (head) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}