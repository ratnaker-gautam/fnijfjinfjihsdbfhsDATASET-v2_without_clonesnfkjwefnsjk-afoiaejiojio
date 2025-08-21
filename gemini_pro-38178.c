//GEMINI-pro DATASET v1.0 Category: Linked list operations ; Style: safe
#include <stdio.h>
#include <stdlib.h>

// Node structure
struct node {
    int data;
    struct node *next;
};

// Function to create a new node
struct node *create_node(int data) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    if (new_node == NULL) {
        printf("Error: Could not allocate memory for new node.\n");
        return NULL;
    }
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

// Function to insert a node at the beginning of the linked list
void insert_at_beginning(struct node **head, int data) {
    struct node *new_node = create_node(data);
    if (new_node == NULL) {
        return;
    }
    new_node->next = *head;
    *head = new_node;
}

// Function to insert a node at the end of the linked list
void insert_at_end(struct node **head, int data) {
    struct node *new_node = create_node(data);
    if (new_node == NULL) {
        return;
    }
    if (*head == NULL) {
        *head = new_node;
        return;
    }
    struct node *current_node = *head;
    while (current_node->next != NULL) {
        current_node = current_node->next;
    }
    current_node->next = new_node;
}

// Function to insert a node at a given position in the linked list
void insert_at_position(struct node **head, int data, int position) {
    if (position < 0) {
        printf("Error: Invalid position.\n");
        return;
    }
    if (position == 0) {
        insert_at_beginning(head, data);
        return;
    }
    struct node *new_node = create_node(data);
    if (new_node == NULL) {
        return;
    }
    struct node *current_node = *head;
    int current_position = 0;
    while (current_node != NULL && current_position < position - 1) {
        current_node = current_node->next;
        current_position++;
    }
    if (current_node == NULL) {
        printf("Error: Invalid position.\n");
        free(new_node);
        return;
    }
    new_node->next = current_node->next;
    current_node->next = new_node;
}

// Function to delete a node from the beginning of the linked list
void delete_from_beginning(struct node **head) {
    if (*head == NULL) {
        printf("Error: Linked list is empty.\n");
        return;
    }
    struct node *temp = *head;
    *head = (*head)->next;
    free(temp);
}

// Function to delete a node from the end of the linked list
void delete_from_end(struct node **head) {
    if (*head == NULL) {
        printf("Error: Linked list is empty.\n");
        return;
    }
    if ((*head)->next == NULL) {
        free(*head);
        *head = NULL;
        return;
    }
    struct node *current_node = *head;
    while (current_node->next->next != NULL) {
        current_node = current_node->next;
    }
    free(current_node->next);
    current_node->next = NULL;
}

// Function to delete a node from a given position in the linked list
void delete_from_position(struct node **head, int position) {
    if (position < 0) {
        printf("Error: Invalid position.\n");
        return;
    }
    if (position == 0) {
        delete_from_beginning(head);
        return;
    }
    struct node *current_node = *head;
    int current_position = 0;
    while (current_node != NULL && current_position < position - 1) {
        current_node = current_node->next;
        current_position++;
    }
    if (current_node == NULL || current_node->next == NULL) {
        printf("Error: Invalid position.\n");
        return;
    }
    struct node *temp = current_node->next;
    current_node->next = temp->next;
    free(temp);
}

// Function to print the linked list
void print_linked_list(struct node *head) {
    struct node *current_node = head;
    while (current_node != NULL) {
        printf("%d ", current_node->data);
        current_node = current_node->next;
    }
    printf("\n");
}

// Main function
int main() {
    // Create a linked list
    struct node *head = NULL;

    // Insert some nodes into the linked list
    insert_at_beginning(&head, 10);
    insert_at_end(&head, 20);
    insert_at_position(&head, 30, 1);

    // Print the linked list
    printf("Linked list: ");
    print_linked_list(head);

    // Delete some nodes from the linked list
    delete_from_beginning(&head);
    delete_from_end(&head);
    delete_from_position(&head, 1);

    // Print the linked list
    printf("Linked list after deletions: ");
    print_linked_list(head);

    // Free the linked list
    while (head != NULL) {
        struct node *temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}