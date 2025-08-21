//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: sophisticated
#include <stdlib.h>
#include <stdio.h>

// A linked list node
typedef struct node {
    int value;
    struct node *next;
} node_t;

// Create a new node
node_t *create_node(int value) {
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = NULL;
    return new_node;
}

// Insert a node into a linked list
void insert_node(node_t **head, node_t *new_node) {
    if (*head == NULL) {
        *head = new_node;
    } else {
        node_t *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

// Sort a linked list using bucket sort
void bucket_sort(node_t **head) {
    // Create an array of buckets
    int num_buckets = 10;
    node_t **buckets = (node_t **)malloc(sizeof(node_t *) * num_buckets);
    for (int i = 0; i < num_buckets; i++) {
        buckets[i] = NULL;
    }

    // Distribute the nodes into the buckets
    node_t *current = *head;
    while (current != NULL) {
        int bucket_index = current->value / num_buckets;
        insert_node(&buckets[bucket_index], current);
        current = current->next;
    }

    // Sort each bucket
    for (int i = 0; i < num_buckets; i++) {
        insertion_sort(&buckets[i]);
    }

    // Concatenate the buckets into a single linked list
    *head = NULL;
    for (int i = 0; i < num_buckets; i++) {
        node_t *bucket = buckets[i];
        while (bucket != NULL) {
            insert_node(head, bucket);
            bucket = bucket->next;
        }
    }

    // Free the buckets
    free(buckets);
}

// Insertion sort a linked list
void insertion_sort(node_t **head) {
    node_t *current = *head;
    while (current != NULL) {
        node_t *next = current->next;
        node_t *prev = NULL;
        while (next != NULL && next->value < current->value) {
            prev = next;
            next = next->next;
        }
        if (prev != NULL) {
            prev->next = current->next;
            current->next = next;
        } else {
            *head = current->next;
            current->next = next;
        }
        current = next;
    }
}

// Print a linked list
void print_list(node_t *head) {
    node_t *current = head;
    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");
}

// Test the bucket sort function
int main() {
    // Create a linked list
    node_t *head = NULL;
    insert_node(&head, create_node(5));
    insert_node(&head, create_node(3));
    insert_node(&head, create_node(1));
    insert_node(&head, create_node(2));
    insert_node(&head, create_node(4));

    // Print the original linked list
    printf("Original linked list: ");
    print_list(head);

    // Sort the linked list using bucket sort
    bucket_sort(&head);

    // Print the sorted linked list
    printf("Sorted linked list: ");
    print_list(head);

    return 0;
}