//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int data;
    struct node* next;
} Node;

Node* create_node(int data) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

void print_list(Node* head) {
    while (head!= NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

void push(Node** head_ref, int new_data) {
    Node* new_node = create_node(new_data);
    new_node->next = *head_ref;
    *head_ref = new_node;
}

void pop(Node** head_ref) {
    Node* temp = *head_ref;
    *head_ref = temp->next;
    free(temp);
}

int main() {
    Node* head = NULL;
    char choice;

    do {
        printf("1. Push\n2. Pop\n3. Print List\n4. Exit\n");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            int data;
            printf("Enter data to push: ");
            scanf("%d", &data);
            push(&head, data);
            break;

        case '2':
            pop(&head);
            break;

        case '3':
            print_list(head);
            break;

        case '4':
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (1);

    return 0;
}