//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

int main() {
    Node* head = NULL;
    int i, choice, data;

    printf("Welcome to the C Database Simulation!\n");

    while (1) {
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Delete\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data: ");
                scanf("%d", &data);
                insert(head, data);
                break;
            case 2:
                printf("Enter data to search for: ");
                scanf("%d", &data);
                search(head, data);
                break;
            case 3:
                printf("Enter data to delete: ");
                scanf("%d", &data);
                delete(head, data);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

void insert(Node* head, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        Node* tail = head;
        while (tail->next) {
            tail = tail->next;
        }
        tail->next = newNode;
    }
}

void search(Node* head, int data) {
    Node* current = head;

    while (current) {
        if (current->data == data) {
            printf("Data found: %d\n", current->data);
            return;
        }
        current = current->next;
    }

    printf("Data not found.\n");
}

void delete(Node* head, int data) {
    Node* previous = NULL;
    Node* current = head;

    while (current) {
        if (current->data == data) {
            if (previous) {
                previous->next = current->next;
            } else {
                head = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }

    printf("Data not found.\n");
}