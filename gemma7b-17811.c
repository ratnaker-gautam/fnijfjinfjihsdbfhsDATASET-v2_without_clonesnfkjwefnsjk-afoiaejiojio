//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void display_menu() {
    printf("---------------------------------------------------\n");
    printf("1. Add Item\n");
    printf("2. Remove Item\n");
    printf("3. Update Quantity\n");
    printf("4. Search Item\n");
    printf("5. Exit\n");
    printf("---------------------------------------------------\n");
}

int main() {
    int choice, item_no;
    char item_name[50];
    int quantity;
    float price;

    // Initialize the items array
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].quantity = 0;
    }

    // Main loop
    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter item name: ");
                scanf("%s", item_name);
                printf("Enter quantity: ");
                scanf("%d", &quantity);
                printf("Enter price: ");
                scanf("%f", &price);

                // Add item to the array
                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (items[i].quantity == 0) {
                        strcpy(items[i].name, item_name);
                        items[i].quantity = quantity;
                        items[i].price = price;
                        break;
                    }
                }

                printf("Item added successfully.\n");
                break;

            case 2:
                printf("Enter item name: ");
                scanf("%s", item_name);

                // Remove item from the array
                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (strcmp(items[i].name, item_name) == 0) {
                        items[i].quantity = 0;
                        printf("Item removed successfully.\n");
                        break;
                    }
                }

                break;

            case 3:
                printf("Enter item name: ");
                scanf("%s", item_name);
                printf("Enter new quantity: ");
                scanf("%d", &quantity);

                // Update item quantity
                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (strcmp(items[i].name, item_name) == 0) {
                        items[i].quantity = quantity;
                        printf("Item quantity updated successfully.\n");
                        break;
                    }
                }

                break;

            case 4:
                printf("Enter item name: ");
                scanf("%s", item_name);

                // Search for item
                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (strcmp(items[i].name, item_name) == 0) {
                        printf("Item name: %s\n", items[i].name);
                        printf("Quantity: %d\n", items[i].quantity);
                        printf("Price: %.2f\n", items[i].price);
                        break;
                    }
                }

                break;

            case 5:
                printf("Thank you for using the Medical Store Management System.\n");
                exit(0);
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}