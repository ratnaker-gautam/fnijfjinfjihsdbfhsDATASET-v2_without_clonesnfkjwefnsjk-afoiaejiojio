//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Warehouse Struct
typedef struct {
    char name[50];
    int stock;
    struct node *next;
} inventory;

typedef struct node {
    inventory data;
    struct node *next;
} node;

node *head = NULL;

void addItem(char *name, int qty) {
    node *newNode = (node *)malloc(sizeof(node));
    inventory newItem;
    strcpy(newItem.name, name);
    newItem.stock = qty;
    newNode->data = newItem;
    newNode->next = head;
    head = newNode;
}

void searchItem(char *name) {
    node *current = head;
    int found = 0;

    while (current != NULL) {
        if (strcmp(current->data.name, name) == 0) {
            printf("Item Name: %s, Stock: %d\n", current->data.name, current->data.stock);
            found = 1;
            break;
        }
        current = current->next;
    }

    if (!found)
        printf("Item not found.\n");
}

void updateStock(char *name, int qty) {
    node *current = head;
    int found = 0;

    while (current != NULL) {
        if (strcmp(current->data.name, name) == 0) {
            current->data.stock += qty;
            found = 1;
            break;
        }
        current = current->next;
    }

    if (!found)
        printf("Item not found.\n");
}

int main() {
    int choice, qty;
    char name[50];

    addItem("Book", 10);
    addItem("Pen", 50);
    addItem("Laptop", 3);

    printf("Warehouse Management System\n");
    printf("1. Search Item\n");
    printf("2. Update Stock\n");
    printf("3. Exit\n");

    while (1) {
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter item name: ");
                scanf("%s", name);
                searchItem(name);
                break;
            case 2:
                printf("Enter item name: ");
                scanf("%s", name);
                printf("Enter quantity: ");
                scanf("%d", &qty);
                updateStock(name, qty);
                break;
            case 3:
                printf("Exiting the system...\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}