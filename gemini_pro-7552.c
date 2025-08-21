//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a node in the linked list
struct node {
    char data;
    struct node *next;
};

// Function to create a new node
struct node *create_node(char data) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

// Function to insert a node at the beginning of the linked list
void insert_at_beginning(struct node **head, char data) {
    struct node *new_node = create_node(data);
    new_node->next = *head;
    *head = new_node;
}

// Function to insert a node at the end of the linked list
void insert_at_end(struct node **head, char data) {
    struct node *new_node = create_node(data);
    if (*head == NULL) {
        *head = new_node;
        return;
    }
    struct node *temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = new_node;
}

// Function to delete a node from the beginning of the linked list
void delete_from_beginning(struct node **head) {
    if (*head == NULL) {
        return;
    }
    struct node *temp = *head;
    *head = temp->next;
    free(temp);
}

// Function to delete a node from the end of the linked list
void delete_from_end(struct node **head) {
    if (*head == NULL) {
        return;
    }
    if ((*head)->next == NULL) {
        free(*head);
        *head = NULL;
        return;
    }
    struct node *temp = *head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }
    free(temp->next);
    temp->next = NULL;
}

// Function to check if the linked list is empty
int is_empty(struct node *head) {
    return head == NULL;
}

// Function to print the linked list
void print_linked_list(struct node *head) {
    struct node *temp = head;
    while (temp != NULL) {
        printf("%c ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int len = strlen(str);
    struct node *head = NULL;
    for (int i = 0; i < len; i++) {
        insert_at_end(&head, str[i]);
    }
    struct node *temp = head;
    int is_palindrome = 1;
    while (temp != NULL && temp->next != NULL) {
        if (temp->data != temp->next->data) {
            is_palindrome = 0;
            break;
        }
        temp = temp->next->next;
    }
    while (!is_empty(head)) {
        delete_from_beginning(&head);
    }
    return is_palindrome;
}

int main() {
    char str[] = "racecar";
    if (is_palindrome(str)) {
        printf("%s is a palindrome\n", str);
    } else {
        printf("%s is not a palindrome\n", str);
    }
    return 0;
}