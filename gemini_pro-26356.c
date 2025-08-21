//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the product structure
typedef struct product {
    int id;             // Product ID
    char name[50];      // Product name
    int quantity;       // Product quantity
    float price;        // Product price
} product;

// Define the linked list node structure
typedef struct node {
    product data;       // Product data
    struct node *next;  // Pointer to the next node
} node;

// Create a new product
product create_product(int id, char name[], int quantity, float price) {
    product p;
    p.id = id;
    strcpy(p.name, name);
    p.quantity = quantity;
    p.price = price;
    return p;
}

// Create a new node
node *create_node(product p) {
    node *n = (node *)malloc(sizeof(node));
    n->data = p;
    n->next = NULL;
    return n;
}

// Insert a node at the beginning of the linked list
void insert_at_beginning(node **head, node *new_node) {
    new_node->next = *head;
    *head = new_node;
}

// Insert a node at the end of the linked list
void insert_at_end(node **head, node *new_node) {
    if (*head == NULL) {
        *head = new_node;
        return;
    }
    node *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
}

// Insert a node after a given node
void insert_after(node *prev_node, node *new_node) {
    if (prev_node == NULL) {
        printf("Previous node cannot be NULL");
        return;
    }
    new_node->next = prev_node->next;
    prev_node->next = new_node;
}

// Delete a node from the linked list
void delete_node(node **head, node *node_to_delete) {
    if (*head == node_to_delete) {
        *head = node_to_delete->next;
        free(node_to_delete);
        return;
    }
    node *current = *head;
    while (current->next != node_to_delete) {
        current = current->next;
    }
    current->next = node_to_delete->next;
    free(node_to_delete);
}

// Search for a product in the linked list
node *search_product(node *head, int id) {
    node *current = head;
    while (current != NULL) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Print the linked list
void print_linked_list(node *head) {
    node *current = head;
    while (current != NULL) {
        printf("Product ID: %d\n", current->data.id);
        printf("Product Name: %s\n", current->data.name);
        printf("Product Quantity: %d\n", current->data.quantity);
        printf("Product Price: %.2f\n\n", current->data.price);
        current = current->next;
    }
}

// Main function
int main() {
    // Create a linked list of products
    node *head = NULL;
    insert_at_beginning(&head, create_node(create_product(1, "Product 1", 10, 100.00)));
    insert_at_end(&head, create_node(create_product(2, "Product 2", 20, 200.00)));
    insert_after(head, create_node(create_product(3, "Product 3", 30, 300.00)));

    // Print the linked list
    printf("Product Inventory:\n");
    print_linked_list(head);

    // Search for a product in the linked list
    int id_to_search;
    printf("\nEnter product ID to search for: ");
    scanf("%d", &id_to_search);
    node *found_node = search_product(head, id_to_search);
    if (found_node != NULL) {
        printf("\nProduct found:\n");
        printf("Product ID: %d\n", found_node->data.id);
        printf("Product Name: %s\n", found_node->data.name);
        printf("Product Quantity: %d\n", found_node->data.quantity);
        printf("Product Price: %.2f\n", found_node->data.price);
    } else {
        printf("\nProduct not found!\n");
    }

    // Delete a node from the linked list
    int id_to_delete;
    printf("\nEnter product ID to delete: ");
    scanf("%d", &id_to_delete);
    node *node_to_delete = search_product(head, id_to_delete);
    if (node_to_delete != NULL) {
        delete_node(&head, node_to_delete);
        printf("\nProduct deleted!\n");
    } else {
        printf("\nProduct not found!\n");
    }

    // Print the linked list
    printf("\nUpdated product inventory:\n");
    print_linked_list(head);

    return 0;
}