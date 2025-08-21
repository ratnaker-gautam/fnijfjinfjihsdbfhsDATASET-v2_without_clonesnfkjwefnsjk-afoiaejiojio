//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Node structure for linked list
struct Node {
    char data[MAX_SIZE];
    struct Node *next;
};

// Function to create a new node
struct Node *createNode(char *data) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    strcpy(node->data, data);
    node->next = NULL;
    return node;
}

// Function to insert a new node in the linked list
void insertNode(struct Node *head, char *data) {
    struct Node *node = createNode(data);
    if (head == NULL) {
        head = node;
        return;
    }
    struct Node *temp = head;
    while (temp->next!= NULL) {
        temp = temp->next;
    }
    temp->next = node;
    return;
}

// Function to search for a node in the linked list
struct Node *searchNode(struct Node *head, char *data) {
    struct Node *temp = head;
    while (temp!= NULL) {
        if (strcmp(temp->data, data) == 0) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

// Function to delete a node from the linked list
void deleteNode(struct Node *head, char *data) {
    struct Node *temp = head;
    if (strcmp(temp->data, data) == 0) {
        head = temp->next;
        free(temp);
        return;
    }
    while (temp->next!= NULL && strcmp(temp->next->data, data)!= 0) {
        temp = temp->next;
    }
    if (temp->next!= NULL) {
        struct Node *node = temp->next;
        temp->next = temp->next->next;
        free(node);
    }
    return;
}

// Function to display the linked list
void displayList(struct Node *head) {
    struct Node *temp = head;
    while (temp!= NULL) {
        printf("%s ", temp->data);
        temp = temp->next;
    }
    printf("\n");
    return;
}

// Main function
int main() {
    struct Node *head = NULL;
    char choice;
    while (1) {
        printf("\nEnter your choice:\n");
        printf("1. Insert a node\n");
        printf("2. Search for a node\n");
        printf("3. Delete a node\n");
        printf("4. Display the list\n");
        printf("5. Exit\n");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                char data[MAX_SIZE];
                printf("Enter the data: ");
                scanf("%s", data);
                insertNode(head, data);
                break;
            case '2':
                char searchData[MAX_SIZE];
                printf("Enter the data to search: ");
                scanf("%s", searchData);
                struct Node *result = searchNode(head, searchData);
                if (result == NULL) {
                    printf("Node not found\n");
                }
                else {
                    printf("Node found\n");
                }
                break;
            case '3':
                char deleteData[MAX_SIZE];
                printf("Enter the data to delete: ");
                scanf("%s", deleteData);
                deleteNode(head, deleteData);
                break;
            case '4':
                displayList(head);
                break;
            case '5':
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}