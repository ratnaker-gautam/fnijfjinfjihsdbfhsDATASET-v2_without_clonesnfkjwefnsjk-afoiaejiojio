//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void calculateTotal(int items_count) {
    float total = 0;
    for (int i = 0; i < items_count; i++) {
        total += items[i].quantity * items[i].price;
    }
    printf("Total: $%.2f\n", total);
}

int main() {
    int items_count = 0;
    char command;

    // Initialize items
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].quantity = 0;
        items[i].price = 0.0f;
    }

    // Menu loop
    while (1) {
        printf("Enter command (add/remove/view/total): ");
        scanf(" %c", &command);

        switch (command) {
            case 'a':
                // Add item
                items[items_count].name[0] = '\0';
                printf("Enter item name: ");
                scanf(" %s", items[items_count].name);
                printf("Enter item quantity: ");
                scanf(" %d", &items[items_count].quantity);
                printf("Enter item price: ");
                scanf(" %f", &items[items_count].price);
                items_count++;
                break;
            case 'r':
                // Remove item
                printf("Enter item name: ");
                scanf(" %s", items[items_count].name);
                for (int i = 0; i < items_count; i++) {
                    if (strcmp(items[i].name, items[items_count].name) == 0) {
                        items[i].quantity = 0;
                        break;
                    }
                }
                items_count--;
                break;
            case 'v':
                // View items
                for (int i = 0; i < items_count; i++) {
                    printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
                }
                break;
            case 't':
                // Calculate total
                calculateTotal(items_count);
                break;
            default:
                printf("Invalid command.\n");
        }

        // Exit menu loop
        if (command == 'q') {
            break;
        }
    }

    return 0;
}