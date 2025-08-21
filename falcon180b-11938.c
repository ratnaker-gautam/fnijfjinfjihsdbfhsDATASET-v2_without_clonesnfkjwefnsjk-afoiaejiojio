//Falcon-180B DATASET v1.0 Category: QR code reader ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_SIZE 1000

struct node {
    int data;
    struct node *next;
};

struct node *head = NULL;

void add_node(int data) {
    struct node *new_node = (struct node *) malloc(sizeof(struct node));
    new_node->data = data;
    new_node->next = NULL;
    if (head == NULL) {
        head = new_node;
        return;
    }
    struct node *temp = head;
    while (temp->next!= NULL) {
        temp = temp->next;
    }
    temp->next = new_node;
}

void delete_node(int data) {
    if (head == NULL) {
        return;
    }
    if (head->data == data) {
        struct node *temp = head;
        head = head->next;
        free(temp);
        return;
    }
    struct node *temp = head;
    while (temp->next!= NULL && temp->next->data!= data) {
        temp = temp->next;
    }
    if (temp->next == NULL) {
        return;
    }
    struct node *node_to_delete = temp->next;
    temp->next = temp->next->next;
    free(node_to_delete);
}

void print_list() {
    struct node *temp = head;
    while (temp!= NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int choice = 0;
    while (choice!= 4) {
        printf("\n1. Add node\n2. Delete node\n3. Print list\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                int data;
                printf("Enter data to add: ");
                scanf("%d", &data);
                add_node(data);
                break;
            case 2:
                int del_data;
                printf("Enter data to delete: ");
                scanf("%d", &del_data);
                delete_node(del_data);
                break;
            case 3:
                print_list();
                break;
            case 4:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}