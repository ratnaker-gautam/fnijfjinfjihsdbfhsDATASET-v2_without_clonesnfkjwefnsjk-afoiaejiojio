//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100

struct item {
    char name[20];
    float price;
    int quantity;
};

void add_item(struct item *items, int count, char name[20], float price, int quantity) {
    if (count >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        exit(1);
    }

    strcpy(items[count].name, name);
    items[count].price = price;
    items[count].quantity = quantity;

    printf("Item added: %s\n", items[count].name);
}

void display_items(struct item items[], int count) {
    printf("\nItems:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s\nPrice: $%.2f\nQuantity: %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

int main() {
    struct item items[MAX_ITEMS];
    int count = 0;

    printf("\nWelcome to the post-apocalyptic expense tracker!\n");

    while (1) {
        printf("\nOptions:\n1. Add item\n2. Display items\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[20];
            float price;
            int quantity;

            printf("Enter item name: ");
            scanf("%s", name);

            printf("Enter item price: $");
            scanf("%f", &price);

            printf("Enter item quantity: ");
            scanf("%d", &quantity);

            add_item(items, count, name, price, quantity);
            break;

        case 2:
            display_items(items, count);
            break;

        case 3:
            printf("\nExiting...\n");
            exit(0);

        default:
            printf("Invalid option.\n");
        }
    }

    return 0;
}