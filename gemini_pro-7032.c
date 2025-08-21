//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define the node structure for the linked list
typedef struct node {
    char *data;
    struct node *next;
} node;

// Create a new node with the given data and next pointer
node *new_node(char *data, node *next) {
    node *new_node = malloc(sizeof(node));
    new_node->data = data;
    new_node->next = next;
    return new_node;
}

// Insert a new node at the beginning of the linked list
node *insert_at_beginning(node *head, char *data) {
    return new_node(data, head);
}

// Insert a new node at the end of the linked list
node *insert_at_end(node *head, char *data) {
    if (head == NULL) {
        return new_node(data, NULL);
    } else {
        node *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node(data, NULL);
        return head;
    }
}

// Delete a node from the linked list
node *delete_node(node *head, char *data) {
    if (head == NULL) {
        return NULL;
    } else if (strcmp(head->data, data) == 0) {
        return head->next;
    } else {
        node *current = head;
        while (current->next != NULL) {
            if (strcmp(current->next->data, data) == 0) {
                current->next = current->next->next;
                return head;
            }
            current = current->next;
        }
        return head;
    }
}

// Print the linked list
void print_list(node *head) {
    node *current = head;
    while (current != NULL) {
        printf("%s ", current->data);
        current = current->next;
    }
    printf("\n");
}

// Get the length of the linked list
int get_length(node *head) {
    int length = 0;
    node *current = head;
    while (current != NULL) {
        length++;
        current = current->next;
    }
    return length;
}

// Reverse the linked list
node *reverse_list(node *head) {
    node *prev = NULL;
    node *current = head;
    while (current != NULL) {
        node *next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

// Main function
int main() {
    // Create a linked list of characters
    node *head = NULL;
    head = insert_at_beginning(head, "R");
    head = insert_at_beginning(head, "o");
    head = insert_at_beginning(head, "m");
    head = insert_at_beginning(head, "e");
    head = insert_at_end(head, "o");
    head = insert_at_end(head, " ");
    head = insert_at_end(head, "a");
    head = insert_at_end(head, "n");
    head = insert_at_end(head, "d");
    head = insert_at_end(head, " ");
    head = insert_at_end(head, "J");
    head = insert_at_end(head, "u");
    head = insert_at_end(head, "l");
    head = insert_at_end(head, "i");
    head = insert_at_end(head, "e");
    head = insert_at_end(head, "t");

    // Print the original linked list
    printf("Original linked list: ");
    print_list(head);

    // Get the length of the linked list
    int length = get_length(head);
    printf("Length of the linked list: %d\n", length);

    // Reverse the linked list
    head = reverse_list(head);

    // Print the reversed linked list
    printf("Reversed linked list: ");
    print_list(head);

    // Delete a node from the linked list
    head = delete_node(head, "a");

    // Print the linked list after deleting the node
    printf("Linked list after deleting the node: ");
    print_list(head);

    return 0;
}