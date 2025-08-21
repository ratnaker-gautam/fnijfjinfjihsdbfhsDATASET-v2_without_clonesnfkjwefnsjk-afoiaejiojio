//GEMINI-pro DATASET v1.0 Category: Linked list operations ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a node
struct node {
    int data;
    struct node *next;
};

// Create a new node
struct node *create_node(int data) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data = data;
    new_node->next = NULL;

    return new_node;
}

// Insert a node at the beginning of the list
void insert_at_beginning(struct node **head, int data) {
    struct node *new_node = create_node(data);
    new_node->next = *head;
    *head = new_node;
}

// Insert a node at the end of the list
void insert_at_end(struct node **head, int data) {
    struct node *new_node = create_node(data);
    if (*head == NULL) {
        *head = new_node;
    } else {
        struct node *temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

// Insert a node at a given position
void insert_at_position(struct node **head, int data, int position) {
    struct node *new_node = create_node(data);
    if (position == 0) {
        insert_at_beginning(head, data);
    } else {
        struct node *temp = *head;
        int count = 0;
        while (temp->next != NULL && count < position - 1) {
            temp = temp->next;
            count++;
        }
        new_node->next = temp->next;
        temp->next = new_node;
    }
}

// Delete a node from the beginning of the list
void delete_from_beginning(struct node **head) {
    if (*head == NULL) {
        return;
    }
    struct node *temp = *head;
    *head = (*head)->next;
    free(temp);
}

// Delete a node from the end of the list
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

// Delete a node from a given position
void delete_from_position(struct node **head, int position) {
    if (*head == NULL) {
        return;
    }
    if (position == 0) {
        delete_from_beginning(head);
    } else {
        struct node *temp = *head;
        int count = 0;
        while (temp->next != NULL && count < position - 1) {
            temp = temp->next;
            count++;
        }
        if (temp->next == NULL) {
            return;
        }
        struct node *to_delete = temp->next;
        temp->next = to_delete->next;
        free(to_delete);
    }
}

// Print the list
void print_list(struct node *head) {
    struct node *temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

// Main function
int main() {
    struct node *head = NULL;

    insert_at_end(&head, 1);
    insert_at_end(&head, 2);
    insert_at_end(&head, 3);
    insert_at_end(&head, 4);
    insert_at_end(&head, 5);

    print_list(head);  // Output: 1 2 3 4 5

    insert_at_beginning(&head, 0);

    print_list(head);  // Output: 0 1 2 3 4 5

    insert_at_position(&head, 2, 3);

    print_list(head);  // Output: 0 1 2 3 4 5 2

    delete_from_beginning(&head);

    print_list(head);  // Output: 1 2 3 4 5 2

    delete_from_end(&head);

    print_list(head);  // Output: 1 2 3 4 5

    delete_from_position(&head, 2);

    print_list(head);  // Output: 1 2 4 5

    return 0;
}