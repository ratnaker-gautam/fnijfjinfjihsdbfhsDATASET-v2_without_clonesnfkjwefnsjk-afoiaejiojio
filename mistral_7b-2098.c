//MISTRAL-7B DATASET v1.0 Category: Password management ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define MAX_SIZE 100
typedef struct Node {
    char password[MAX_SIZE];
    char username[MAX_SIZE];
    struct Node* next;
} Node;
Node* head = NULL;
void add_password(char* username, char* password) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    strcpy(new_node->username, username);
    strcpy(new_node->password, password);
    new_node->next = head;
    head = new_node;
}
void display_password(Node* current) {
    if (current != NULL) {
        printf("Username: %s\n", current->username);
        printf("Password: %s\n", current->password);
        display_password(current->next);
    }
}
bool search_password(char* username) {
    Node* current = head;
    while (current != NULL) {
        if (strcmp(current->username, username) == 0) {
            return true;
        }
        current = current->next;
    }
    return false;
}
void recursive_password_manager(Node* current, char* new_username, char* new_password) {
    if (current == NULL) {
        add_password(new_username, new_password);
        return;
    }
    if (strcmp(current->username, new_username) < 0) {
        recursive_password_manager(current->next, new_username, new_password);
    } else if (strcmp(current->username, new_username) == 0) {
        printf("Error: Username already exists.\n");
        return;
    } else {
        recursive_password_manager(current->next, new_username, new_password);
    }
}
int main() {
    char username[MAX_SIZE], password[MAX_SIZE];
    char new_username[MAX_SIZE], new_password[MAX_SIZE];
    int choice;
    while (true) {
        printf("\nPassword Manager\n1. Add Password\n2. Display Passwords\n3. Search Password\n4. Exit\nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter new username: ");
                scanf("%s", new_username);
                printf("Enter new password: ");
                scanf("%s", new_password);
                recursive_password_manager(head, new_username, new_password);
                break;
            case 2:
                if (head == NULL) {
                    printf("No passwords found.\n");
                } else {
                    display_password(head);
                }
                break;
            case 3:
                printf("Enter username to search: ");
                scanf("%s", username);
                if (search_password(username)) {
                    printf("Password found.\n");
                } else {
                    printf("Password not found.\n");
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}