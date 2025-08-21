//GEMINI-pro DATASET v1.0 Category: Linked list operations ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;
} node;

node *head = NULL;

void add_head(int data) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;
    new_node->next = head;
    head = new_node;
}

void add_tail(int data) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;
    new_node->next = NULL;
    if (head == NULL) {
        head = new_node;
    } else {
        node *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

int remove_head() {
    if (head == NULL) {
        return -1;
    }
    int data = head->data;
    node *next_node = head->next;
    free(head);
    head = next_node;
    return data;
}

int remove_tail() {
    if (head == NULL) {
        return -1;
    }
    int data;
    if (head->next == NULL) {
        data = head->data;
        free(head);
        head = NULL;
        return data;
    } else {
        node *current = head;
        while (current->next->next != NULL) {
            current = current->next;
        }
        data = current->next->data;
        free(current->next);
        current->next = NULL;
        return data;
    }
}

void print_list() {
    node *current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    printf("Welcome to the post-apocalyptic linked list!\n");
    int choice;
    do {
        printf("1. Add to head\n");
        printf("2. Add to tail\n");
        printf("3. Remove from head\n");
        printf("4. Remove from tail\n");
        printf("5. Print list\n");
        printf("6. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                int data;
                printf("Enter data: ");
                scanf("%d", &data);
                add_head(data);
                break;
            case 2:
                printf("Enter data: ");
                scanf("%d", &data);
                add_tail(data);
                break;
            case 3:
                data = remove_head();
                if (data == -1) {
                    printf("List is empty.\n");
                } else {
                    printf("Removed %d from head.\n", data);
                }
                break;
            case 4:
                data = remove_tail();
                if (data == -1) {
                    printf("List is empty.\n");
                } else {
                    printf("Removed %d from tail.\n", data);
                }
                break;
            case 5:
                print_list();
                break;
            case 6:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 6);
    return 0;
}