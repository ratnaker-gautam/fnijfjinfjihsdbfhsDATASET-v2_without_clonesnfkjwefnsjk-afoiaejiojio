//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Node structure for the linked list
typedef struct node {
    char email[50];
    struct node* next;
} Node;

// Function to create a new node
Node* create_node(char* email) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    strcpy(new_node->email, email);
    new_node->next = NULL;
    return new_node;
}

// Function to add a new email address to the list
void add_email(Node** head, char* email) {
    Node* new_node = create_node(email);
    if (*head == NULL) {
        *head = new_node;
        return;
    }
    Node* current = *head;
    while (current->next!= NULL) {
        current = current->next;
    }
    current->next = new_node;
}

// Function to print all email addresses in the list
void print_emails(Node* head) {
    if (head == NULL) {
        printf("Mailing list is empty.\n");
        return;
    }
    Node* current = head;
    while (current!= NULL) {
        printf("%s\n", current->email);
        current = current->next;
    }
}

// Function to remove an email address from the list
void remove_email(Node** head, char* email) {
    if (*head == NULL) {
        printf("Email address not found.\n");
        return;
    }
    Node* current = *head;
    if (strcmp(current->email, email) == 0) {
        *head = current->next;
        free(current);
        return;
    }
    while (current->next!= NULL) {
        if (strcmp(current->next->email, email) == 0) {
            current->next = current->next->next;
            free(current->next);
            return;
        }
        current = current->next;
    }
    printf("Email address not found.\n");
}

int main() {
    Node* head = NULL;

    add_email(&head, "john@example.com");
    add_email(&head, "jane@example.com");
    add_email(&head, "bob@example.com");

    printf("Mailing list:\n");
    print_emails(head);

    remove_email(&head, "jane@example.com");

    printf("Mailing list after removing an email address:\n");
    print_emails(head);

    return 0;
}