//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

// Node structure definition
struct Node {
    int data;
    struct Node* next;
};

// Function to create a new node with given data
struct Node* newNode(int data) {
    struct Node* node = (struct Node*) malloc(sizeof(struct Node));
    if (!node) {
        printf("Memory error\n");
        return NULL;
    }
    node->data = data;
    node->next = NULL;
    return node;
}

// Function to add an element to the list
void push(struct Node** head_ref, int new_data) {
    struct Node* new_node = newNode(new_data);
    new_node->next = (*head_ref);
    (*head_ref) = new_node;
}

// Function to remove an element from the list
void pop(struct Node **head_ref) {
    struct Node* temp = *head_ref;
    *head_ref = temp->next;
    free(temp);
}

// Function to print the list
void printList(struct Node* node) {
    while (node!= NULL) {
        printf("%d ", node->data);
        node = node->next;
    }
}

int main() {
    char choice;
    struct Node* head = NULL;

    do {
        printf("\nWarehouse Management System\n");
        printf("1. Add item\n2. Remove item\n3. Print list\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                int item;
                printf("Enter the item to be added: ");
                scanf("%d", &item);
                push(&head, item);
                printf("\nItem added successfully!\n");
                break;
            case '2':
                if (head == NULL) {
                    printf("List is empty.\n");
                } else {
                    pop(&head);
                    printf("\nItem removed successfully!\n");
                }
                break;
            case '3':
                if (head == NULL) {
                    printf("List is empty.\n");
                } else {
                    printf("\nList: ");
                    printList(head);
                }
                break;
            case '4':
                printf("\nExiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice!= '4');

    return 0;
}