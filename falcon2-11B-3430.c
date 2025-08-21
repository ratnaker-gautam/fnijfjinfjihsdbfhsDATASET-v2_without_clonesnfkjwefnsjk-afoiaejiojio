//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: light-weight
#include <stdio.h>

#define MAX_ITEMS 100
#define MAX_ITEMS_PER_DAY 1000

typedef struct item {
    char name[50];
    int quantity;
} item_t;

typedef struct inventory {
    item_t items[MAX_ITEMS];
    int current_day;
    int current_stock;
} inventory_t;

int main() {
    inventory_t inventory;
    inventory.current_day = 1;
    inventory.current_stock = 0;

    for (int i = 0; i < MAX_ITEMS; i++) {
        inventory.items[i].quantity = 0;
    }

    while (1) {
        printf("Enter 1 to add an item, 2 to remove an item, 3 to view inventory, 4 to exit: ");
        int choice = getchar();

        switch (choice) {
            case '1':
                add_item(&inventory);
                break;
            case '2':
                remove_item(&inventory);
                break;
            case '3':
                display_inventory(&inventory);
                break;
            case '4':
                return 0;
            default:
                printf("Invalid choice. Please enter a valid choice.\n");
                break;
        }
    }
}

void add_item(inventory_t* inventory) {
    char item_name[50];
    int quantity;

    printf("Enter the name of the item: ");
    scanf("%s", item_name);

    printf("Enter the quantity of the item: ");
    scanf("%d", &quantity);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(inventory->items[i].name, item_name) == 0) {
            inventory->items[i].quantity += quantity;
            return;
        }
    }

    inventory->items[inventory->current_day].quantity += quantity;
    inventory->current_day++;
}

void remove_item(inventory_t* inventory) {
    char item_name[50];
    int quantity;

    printf("Enter the name of the item: ");
    scanf("%s", item_name);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(inventory->items[i].name, item_name) == 0) {
            inventory->items[i].quantity -= quantity;
            return;
        }
    }

    printf("Item not found in inventory.\n");
}

void display_inventory(inventory_t* inventory) {
    printf("Current day: %d\n", inventory->current_day);
    printf("Current stock: %d\n", inventory->current_stock);
    printf("Items:\n");

    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s: %d\n", inventory->items[i].name, inventory->items[i].quantity);
    }
}