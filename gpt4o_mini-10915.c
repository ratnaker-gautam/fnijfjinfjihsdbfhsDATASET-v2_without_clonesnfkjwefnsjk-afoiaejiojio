//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data[50];
    struct Node* next;
} Node;

Node* createNode(const char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode) {
        strncpy(newNode->data, data, sizeof(newNode->data) - 1);
        newNode->data[sizeof(newNode->data) - 1] = '\0'; // Ensure null-termination
        newNode->next = NULL;
    }
    return newNode;
}

void appendNode(Node** head, const char* data) {
    Node* newNode = createNode(data);
    if (!*head) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void displayList(Node* head) {
    Node* temp = head;
    if (temp == NULL) {
        printf("The list is empty.\n");
        return;
    }
    printf("List contents:\n");
    while (temp) {
        printf("%s -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void deleteNode(Node** head, const char* key) {
    Node* temp = *head, *prev = NULL;
    while (temp != NULL && strcmp(temp->data, key) != 0) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Key '%s' not found in list.\n", key);
        return;
    }
    if (prev == NULL) {
        *head = temp->next; // The node to be deleted is the head
    } else {
        prev->next = temp->next; // Bypass the node to be deleted
    }
    free(temp);
    printf("Node with data '%s' has been deleted.\n", key);
}

void freeList(Node* head) {
    Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
    printf("All nodes have been freed.\n");
}

int main() {
    Node* head = NULL;

    char command[50];
    char data[50];

    printf("Welcome to Linked List Operations Interface!\n");
    printf("Commands: append <data>, delete <data>, display, exit\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "append ", 7) == 0) {
            sscanf(command + 7, "%49[^\n]", data); // Read the data
            appendNode(&head, data);
            printf("Added: '%s' to the list.\n", data);
        } else if (strncmp(command, "delete ", 7) == 0) {
            sscanf(command + 7, "%49[^\n]", data); // Read the data
            deleteNode(&head, data);
        } else if (strcmp(command, "display") == 0) {
            displayList(head);
        } else if (strcmp(command, "exit") == 0) {
            freeList(head);
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }

    return 0;
}