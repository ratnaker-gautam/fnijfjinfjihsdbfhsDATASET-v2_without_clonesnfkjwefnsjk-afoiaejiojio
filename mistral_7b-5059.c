//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Product {
    char name[50];
    int stock;
    struct Product *next;
} Product;

typedef struct Node {
    Product data;
    struct Node *next;
} Node;

Node *head = NULL;

void addProduct(char *name, int stock) {
    Product newProduct;
    strcpy(newProduct.name, name);
    newProduct.stock = stock;

    Node *newNode = (Node *) malloc(sizeof(Node));
    newNode->data = newProduct;

    if (head == NULL) {
        head = newNode;
    } else {
        Node *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void displayInventory() {
    Node *current = head;
    printf("\nCurrent Inventory:\n");
    while (current != NULL) {
        printf("%s: %d\n", current->data.name, current->data.stock);
        current = current->next;
    }
}

void shiftProduct(char *name) {
    Node *current = head;
    Node *previous = NULL;

    while (current != NULL && strcmp(current->data.name, name) != 0) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Product not found in inventory.\n");
        return;
    }

    if (previous == NULL) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    free(current);
    printf("Product '%s' shifted successfully.\n", name);
}

int main() {
    addProduct("Laptop", 10);
    addProduct("Monitor", 5);
    addProduct("Mouse", 20);
    addProduct("Keyboard", 15);

    displayInventory();

    char name[50];
    int shift;

    while (1) {
        printf("\nEnter product name to shift or 'quit' to exit: ");
        scanf("%s", name);

        if (strcmp(name, "quit") == 0) {
            break;
        }

        printf("Enter number of units to shift: ");
        scanf("%d", &shift);

        shiftProduct(name);
    }

    return 0;
}