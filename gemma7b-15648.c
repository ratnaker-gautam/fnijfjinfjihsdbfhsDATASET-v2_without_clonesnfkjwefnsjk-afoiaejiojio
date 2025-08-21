//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

int main() {
    Node* head = NULL;
    int choice, data;

    while (1) {
        printf("Enter 1 to insert, 2 to search, 3 to delete, or 4 to quit: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data: ");
                scanf("%d", &data);
                insert(head, data);
                break;
            case 2:
                printf("Enter data to search: ");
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
                printf("Invalid input.\n");
        }
    }

    return 0;
}

void insert(Node* head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        newNode->next = head;
        head = newNode;
    }
}

void search(Node* head, int data) {
    while (head) {
        if (head->data == data) {
            printf("Data found.\n");
            return;
        } else {
            head = head->next;
        }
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
        } else {
            previous = current;
            current = current->next;
        }
    }

    printf("Data not found.\n");
}