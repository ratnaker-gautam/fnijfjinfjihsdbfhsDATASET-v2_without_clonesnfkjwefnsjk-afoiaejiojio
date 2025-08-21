//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Item;

int main() {
    int choice, index;
    char name[MAX_NAME_LENGTH];
    Item inventory[MAX_ITEMS];

    // Initialize inventory
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(inventory[i].name, "");
        inventory[i].quantity = 0;
    }

    // Main menu
    while (1) {
        printf("Product Inventory System\n");
        printf("1. Add product\n2. Update product\n3. Delete product\n4. View inventory\n5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Add product
                printf("Enter product name: ");
                scanf("%s", name);

                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (strcmp(inventory[i].name, "") == 0) {
                        strcpy(inventory[i].name, name);
                        inventory[i].quantity = 0;
                        printf("Product added successfully.\n");
                        break;
                    }
                }

                break;

            case 2:
                // Update product
                printf("Enter product name: ");
                scanf("%s", name);

                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (strcmp(inventory[i].name, name) == 0) {
                        printf("Enter new product name: ");
                        scanf("%s", inventory[i].name);
                        break;
                    }
                }

                break;

            case 3:
                // Delete product
                printf("Enter product name: ");
                scanf("%s", name);

                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (strcmp(inventory[i].name, name) == 0) {
                        strcpy(inventory[i].name, "");
                        inventory[i].quantity = 0;
                        printf("Product deleted successfully.\n");
                        break;
                    }
                }

                break;

            case 4:
                // View inventory
                printf("Inventory:\n");
                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (strcmp(inventory[i].name, "")!= 0) {
                        printf("%-50s %d\n", inventory[i].name, inventory[i].quantity);
                    }
                }

                break;

            case 5:
                // Exit
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}