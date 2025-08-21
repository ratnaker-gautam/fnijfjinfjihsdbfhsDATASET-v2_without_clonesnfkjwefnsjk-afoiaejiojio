//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Define a node for a doubly linked list. */
struct node {
    char *data;
    struct node *next;
    struct node *prev;
};

/* Create a new node with the given data. */
struct node *new_node(char *data) {
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) {
        perror("malloc");
        exit(1);
    }
    new_node->data = strdup(data);
    new_node->next = NULL;
    new_node->prev = NULL;
    return new_node;
}

/* Insert a new node after the given node. */
void insert_after(struct node *node, struct node *new_node) {
    new_node->next = node->next;
    new_node->prev = node;
    if (node->next != NULL) {
        node->next->prev = new_node;
    }
    node->next = new_node;
}

/* Delete the given node from the list. */
void delete_node(struct node *node) {
    if (node->prev != NULL) {
        node->prev->next = node->next;
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    }
    free(node->data);
    free(node);
}

/* Print the data in the list. */
void print_list(struct node *head) {
    struct node *node = head;
    while (node != NULL) {
        printf("%s ", node->data);
        node = node->next;
    }
    printf("\n");
}

/* Reverse the list. */
struct node *reverse_list(struct node *head) {
    struct node *new_head = NULL;
    struct node *node = head;
    while (node != NULL) {
        struct node *next = node->next;
        node->next = new_head;
        node->prev = next;
        new_head = node;
        node = next;
    }
    return new_head;
}

/* Find the middle node of the list. */
struct node *find_middle_node(struct node *head) {
    struct node *slow = head;
    struct node *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

/* Merge two sorted lists. */
struct node *merge_lists(struct node *head1, struct node *head2) {
    struct node *new_head = NULL;
    struct node *tail = NULL;
    while (head1 != NULL && head2 != NULL) {
        if (strcmp(head1->data, head2->data) < 0) {
            if (new_head == NULL) {
                new_head = head1;
                tail = head1;
            } else {
                tail->next = head1;
                head1->prev = tail;
                tail = head1;
            }
            head1 = head1->next;
        } else {
            if (new_head == NULL) {
                new_head = head2;
                tail = head2;
            } else {
                tail->next = head2;
                head2->prev = tail;
                tail = head2;
            }
            head2 = head2->next;
        }
    }
    while (head1 != NULL) {
        tail->next = head1;
        head1->prev = tail;
        tail = head1;
        head1 = head1->next;
    }
    while (head2 != NULL) {
        tail->next = head2;
        head2->prev = tail;
        tail = head2;
        head2 = head2->next;
    }
    return new_head;
}

/* Sort a list using the merge sort algorithm. */
struct node *merge_sort(struct node *head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }
    struct node *middle = find_middle_node(head);
    struct node *next = middle->next;
    middle->next = NULL;
    struct node *left = merge_sort(head);
    struct node *right = merge_sort(next);
    return merge_lists(left, right);
}

int main() {
    // Create a doubly linked list
    struct node *head = new_node("1");
    insert_after(head, new_node("2"));
    insert_after(head->next, new_node("3"));
    insert_after(head->next->next, new_node("4"));
    insert_after(head->next->next->next, new_node("5"));

    // Print the original list
    printf("Original list: "); 
    print_list(head);

    // Reverse the list
    head = reverse_list(head);

    // Print the reversed list
    printf("Reversed list: "); 
    print_list(head);

    // Find the middle node
    struct node *middle = find_middle_node(head);

    // Print the middle node
    printf("Middle node: %s\n", middle->data);

    // Sort the list
    head = merge_sort(head);

    // Print the sorted list
    printf("Sorted list: "); 
    print_list(head);

    // Delete a node from the list
    delete_node(head->next);

    // Print the list after deleting a node
    printf("List after deleting a node: "); 
    print_list(head);

    return 0;
}