//Falcon-180B DATASET v1.0 Category: Memory management ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

struct node {
    char data[MAX_SIZE];
    struct node* next;
};

void create_node(struct node** head, char* data) {
    struct node* new_node = (struct node*) malloc(sizeof(struct node));
    if (new_node == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    strcpy(new_node->data, data);
    new_node->next = NULL;
    if (*head == NULL) {
        *head = new_node;
    } else {
        struct node* temp = *head;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

void delete_node(struct node** head, char* data) {
    struct node* temp = *head;
    if (temp!= NULL && strcmp(temp->data, data) == 0) {
        *head = temp->next;
        free(temp);
        return;
    }
    while (temp!= NULL && strcmp(temp->data, data)!= 0) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Node not found\n");
    } else {
        struct node* node_to_delete = temp;
        temp = temp->next;
        node_to_delete->next = temp;
        free(node_to_delete);
    }
}

void display_list(struct node* head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("List elements:\n");
    struct node* temp = head;
    while (temp!= NULL) {
        printf("%s\n", temp->data);
        temp = temp->next;
    }
}

int main() {
    struct node* head = NULL;
    char choice;
    do {
        printf("Enter choice:\n");
        printf("1. Create node\n");
        printf("2. Delete node\n");
        printf("3. Display list\n");
        printf("4. Exit\n");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                char data[MAX_SIZE];
                printf("Enter data: ");
                scanf("%s", data);
                create_node(&head, data);
                break;
            case '2':
                printf("Enter data to delete: ");
                scanf("%s", data);
                delete_node(&head, data);
                break;
            case '3':
                display_list(head);
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= '4');
    return 0;
}