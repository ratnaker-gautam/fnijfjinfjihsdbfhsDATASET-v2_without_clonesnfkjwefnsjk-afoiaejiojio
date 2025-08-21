//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for a node in the linked list
struct Node {
    char data[50];
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(char *data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
    strcpy(newNode->data, data);
    newNode->next = NULL;
    return newNode;
}

// Function to insert a node at the end of the linked list
void insertEnd(struct Node** head, char *data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
    } else {
        struct Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Function to display the linked list
void displayList(struct Node* head) {
    struct Node* temp = head;
    printf("Current Linked List: ");
    while (temp != NULL) {
        printf("-> %s ", temp->data);
        temp = temp->next;
    }
    printf("-> NULL\n");
}

// Function to delete a specified node from the linked list
void deleteNode(struct Node** head, char *data) {
    if (*head == NULL) {
        printf("The list is empty. Nothing to delete!\n");
        return;
    }
    
    struct Node* temp = *head;
    struct Node* prev = NULL;

    // If the node to be deleted is the head node
    if (strcmp(temp->data, data) == 0) {
        *head = temp->next;
        free(temp);
        printf("Deleted node with data: %s\n", data);
        return;
    }

    // Search for the node to be deleted
    while (temp != NULL && strcmp(temp->data, data) != 0) {
        prev = temp;
        temp = temp->next;
    }

    // If the node was not found
    if (temp == NULL) {
        printf("Node with data '%s' not found in the list.\n", data);
        return;
    }

    // Unlink the node and free memory
    prev->next = temp->next;
    free(temp);
    printf("Deleted node with data: %s\n", data);
}

// Function to free the entire linked list
void freeList(struct Node* head) {
    struct Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
    printf("All nodes freed, thank you!\n");
}

// Main function to run the linked list operations
int main() {
    struct Node* head = NULL;
    char choice[10];
    char data[50];

    printf("Welcome to the Happy Linked List Program!\n");
    printf("You can perform the following operations:\n");
    printf("1. Insert Data\n");
    printf("2. Delete Data\n");
    printf("3. Display List\n");
    printf("4. Exit\n");

    while (1) {
        printf("Enter your choice (1-4): ");
        fgets(choice, sizeof(choice), stdin);
        
        if (strcmp(choice, "1\n") == 0) {
            printf("Enter data to insert: ");
            fgets(data, sizeof(data), stdin);
            data[strcspn(data, "\n")] = 0; // Remove the newline character
            insertEnd(&head, data);
            printf("Data '%s' inserted successfully!\n", data);
        } else if (strcmp(choice, "2\n") == 0) {
            printf("Enter data to delete: ");
            fgets(data, sizeof(data), stdin);
            data[strcspn(data, "\n")] = 0; // Remove the newline character
            deleteNode(&head, data);
        } else if (strcmp(choice, "3\n") == 0) {
            displayList(head);
        } else if (strcmp(choice, "4\n") == 0) {
            freeList(head);
            printf("Thank you for using the Happy Linked List Program! Goodbye!\n");
            break;
        } else {
            printf("Invalid choice, please try again!\n");
        }
    }

    return 0;
}