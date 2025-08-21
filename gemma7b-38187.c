//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

int main() {
    Node* head = NULL;
    char command[20];
    int choice, number, i, found = 0;

    printf("Welcome to the C Database Simulation!\n");
    printf("Please enter a command (add, search, delete, exit): ");

    scanf("%s", command);

    while (strcmp(command, "exit") != 0) {
        switch (choice) {
            case 'a':
                printf("Enter the number you want to add: ");
                scanf("%d", &number);
                insertNode(&head, number);
                break;
            case 's':
                printf("Enter the number you want to search for: ");
                scanf("%d", &number);
                found = searchNode(head, number);
                if (found) {
                    printf("Node found.\n");
                } else {
                    printf("Node not found.\n");
                }
                break;
            case 'd':
                printf("Enter the number you want to delete: ");
                scanf("%d", &number);
                deleteNode(&head, number);
                break;
            default:
                printf("Invalid command.\n");
        }

        printf("Please enter a command (add, search, delete, exit): ");
        scanf("%s", command);
    }

    printf("Thank you for using the C Database Simulation.\n");

    return 0;
}

void insertNode(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

int searchNode(Node* head, int number) {
    Node* current = head;

    while (current) {
        if (current->data == number) {
            return 1;
        }
        current = current->next;
    }

    return 0;
}

void deleteNode(Node** head, int number) {
    Node* previous = NULL;
    Node* current = *head;

    while (current) {
        if (current->data == number) {
            if (previous) {
                previous->next = current->next;
            } else {
                *head = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }

    return;
}