//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

int main() {
    Node* head = NULL;
    int choice, data;

    // Menu loop
    while (1) {
        printf("\nPlease select an option:");
        printf("\n1. Insert at the beginning");
        printf("\n2. Insert at the end");
        printf("\n3. Delete from the beginning");
        printf("\n4. Delete from the end");
        printf("\n5. Print the list");
        printf("\nEnter your choice:");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data:");
                scanf("%d", &data);
                insertAtBeginning(&head, data);
                break;
            case 2:
                printf("Enter data:");
                scanf("%d", &data);
                insertAtEnd(&head, data);
                break;
            case 3:
                deleteFromBeginning(&head);
                break;
            case 4:
                deleteFromEnd(&head);
                break;
            case 5:
                printLinkedList(head);
                break;
            default:
                printf("Invalid choice!");
                break;
        }

        // Break out of the loop if the user chooses to exit
        if (choice == 6) {
            break;
        }
    }

    return 0;
}

void insertAtBeginning(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = *head;
    *head = newNode;
}

void insertAtEnd(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

void deleteFromBeginning(Node** head) {
    if (*head) {
        Node* temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

void deleteFromEnd(Node** head) {
    if (*head) {
        Node* previous = NULL;
        Node* current = *head;

        while (current->next) {
            previous = current;
            current = current->next;
        }

        if (previous) {
            previous->next = NULL;
        } else {
            *head = NULL;
        }

        free(current);
    }
}

void printLinkedList(Node* head) {
    while (head) {
        printf("%d ", head->data);
        head = head->next;
    }

    printf("\n");
}