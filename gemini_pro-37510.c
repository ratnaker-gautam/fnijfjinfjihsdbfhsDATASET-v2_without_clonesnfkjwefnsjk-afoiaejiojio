//GEMINI-pro DATASET v1.0 Category: Linked list operations ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Create a structure for a node in the linked list
typedef struct node {
    int data;
    struct node *next;
} node_t;

// Create a new node with the given data
node_t *create_node(int data) {
    node_t *new_node = malloc(sizeof(node_t));
    if (new_node == NULL) {
        printf("Error: malloc failed\n");
        return NULL;
    }
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

// Insert a new node at the beginning of the linked list
void insert_at_beginning(node_t **head, int data) {
    node_t *new_node = create_node(data);
    if (new_node == NULL) {
        return;
    }
    new_node->next = *head;
    *head = new_node;
}

// Insert a new node at the end of the linked list
void insert_at_end(node_t **head, int data) {
    node_t *new_node = create_node(data);
    if (new_node == NULL) {
        return;
    }
    if (*head == NULL) {
        *head = new_node;
        return;
    }
    node_t *temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = new_node;
}

// Insert a new node after a given node
void insert_after(node_t *prev_node, int data) {
    if (prev_node == NULL) {
        printf("Error: prev_node is NULL\n");
        return;
    }
    node_t *new_node = create_node(data);
    if (new_node == NULL) {
        return;
    }
    new_node->next = prev_node->next;
    prev_node->next = new_node;
}

// Delete a node from the linked list
void delete_node(node_t **head, int data) {
    if (*head == NULL) {
        printf("Error: linked list is empty\n");
        return;
    }
    node_t *temp = *head;
    node_t *prev = NULL;
    while (temp != NULL) {
        if (temp->data == data) {
            if (prev == NULL) {
                *head = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Error: node not found\n");
}

// Print the linked list
void print_linked_list(node_t *head) {
    printf("Linked list: ");
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

// Get the length of the linked list
int get_length(node_t *head) {
    int length = 0;
    while (head != NULL) {
        length++;
        head = head->next;
    }
    return length;
}

// Reverse the linked list
node_t *reverse_linked_list(node_t *head) {
    node_t *prev = NULL;
    node_t *current = head;
    node_t *next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

// Check if the linked list is empty
int is_empty(node_t *head) {
    return head == NULL;
}

// Main function
int main() {
    // Create a linked list
    node_t *head = NULL;
    
    // Insert some nodes into the linked list
    insert_at_end(&head, 1);
    insert_at_end(&head, 2);
    insert_at_end(&head, 3);
    insert_at_end(&head, 4);
    insert_at_end(&head, 5);
    
    // Print the linked list
    print_linked_list(head);
    
    // Get the length of the linked list
    int length = get_length(head);
    printf("Length of the linked list: %d\n", length);
    
    // Reverse the linked list
    head = reverse_linked_list(head);
    
    // Print the reversed linked list
    print_linked_list(head);
    
    // Delete a node from the linked list
    delete_node(&head, 3);
    
    // Print the linked list after deleting a node
    print_linked_list(head);
    
    // Check if the linked list is empty
    int empty = is_empty(head);
    if (empty) {
        printf("The linked list is empty\n");
    } else {
        printf("The linked list is not empty\n");
    }
    
    // Free the linked list
    while (head != NULL) {
        node_t *temp = head;
        head = head->next;
        free(temp);
    }
    
    return 0;
}