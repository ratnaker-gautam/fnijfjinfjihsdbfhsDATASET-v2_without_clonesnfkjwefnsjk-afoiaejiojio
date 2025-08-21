//MISTRAL-7B DATASET v1.0 Category: Linked list operations ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    char name[20];
    struct Node* next;
} Node;

Node* createNode(int data, char name[]) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    strcpy(newNode->name, name);
    newNode->next = NULL;
    return newNode;
}

void addAtBeginning(Node** head, int data, char name[]) {
    Node* newNode = createNode(data, name);
    newNode->next = *head;
    *head = newNode;
}

void displayList(Node* head) {
    printf("List: ");
    while (head != NULL) {
        printf("(%d, %s) -> ", head->data, head->name);
        head = head->next;
    }
    printf("NULL\n");
}

bool searchList(Node* head, int data) {
    Node* current = head;
    while (current != NULL) {
        if (current->data == data) {
            return true;
        }
        current = current->next;
    }
    return false;
}

int main() {
    Node* head = NULL;
    int choice, data;
    char name[20];

    while (true) {
        printf("\n\033[1;31m*** Linked List Operations ***\n");
        printf("1. Add a new node at the beginning.\n");
        printf("2. Display the list.\n");
        printf("3. Search an element in the list.\n");
        printf("4. Exit.\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data: ");
                scanf("%d", &data);
                printf("Enter name: ");
                scanf("%s", name);
                addAtBeginning(&head, data, name);
                break;

            case 2:
                displayList(head);
                break;

            case 3:
                printf("Enter data to search: ");
                scanf("%d", &data);
                if (searchList(head, data)) {
                    printf("Data found!\n");
                } else {
                    printf("Data not found.\n");
                }
                break;

            case 4:
                freeNodes(head);
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }
}

void freeNodes(Node* head) {
    Node* current = head;
    Node* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}