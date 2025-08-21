//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 30
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    int price;
} Item;

int main() {
    int choice;
    char input[100];
    int quantity;
    int price;
    int i, j;

    Item inventory[MAX_ITEMS];

    // Initialize inventory
    for (i = 0; i < MAX_ITEMS; i++) {
        inventory[i].quantity = 0;
    }

    while (1) {
        printf("1. Add item\n");
        printf("2. Remove item\n");
        printf("3. View inventory\n");
        printf("4. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter item name: ");
            scanf("%s", input);

            for (i = 0; i < MAX_ITEMS; i++) {
                if (inventory[i].quantity == 0) {
                    strcpy(inventory[i].name, input);
                    inventory[i].quantity = 1;
                    break;
                }
            }

            if (i == MAX_ITEMS) {
                printf("Inventory is full.\n");
            }

            break;

        case 2:
            printf("Enter item name: ");
            scanf("%s", input);

            for (i = 0; i < MAX_ITEMS; i++) {
                if (strcmp(inventory[i].name, input) == 0) {
                    inventory[i].quantity = 0;
                    break;
                }
            }

            if (i == MAX_ITEMS) {
                printf("Item not found.\n");
            }

            break;

        case 3:
            printf("Inventory:\n");

            for (i = 0; i < MAX_ITEMS; i++) {
                if (inventory[i].quantity > 0) {
                    printf("%s - %d units - $%d each\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
                }
            }

            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}