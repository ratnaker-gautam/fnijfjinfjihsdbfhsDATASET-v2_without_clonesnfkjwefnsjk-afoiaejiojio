//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node* next;
} Node;

Node* create_node(int data) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    if (!new_node) {
        printf("Memory error\n");
        exit(EXIT_FAILURE);
    }
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

void print_list_recursive(Node* head) {
    if (head == NULL) {
        return;
    }
    printf("%d ", head->data);
    print_list_recursive(head->next);
}

void append_recursive(Node** head, int data) {
    if (*head == NULL) {
        *head = create_node(data);
        return;
    }
    append_recursive(&((*head)->next), data);
}

int main() {
    Node* head = NULL;
    int i;

    for (i = 1; i <= 10; i++) {
        append_recursive(&head, i);
    }

    printf("List: ");
    print_list_recursive(head);
    printf("\n");

    free_list_recursive(head);

    return EXIT_SUCCESS;
}

void free_list_recursive(Node* head) {
    if (head == NULL) {
        return;
    }
    free_list_recursive(head->next);
    free(head);
}