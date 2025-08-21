//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH + 1];
    char description[MAX_DESCRIPTION_LENGTH + 1];
    float price;
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    float total_price;
} Order;

void print_menu(const Item items[], int num_items) {
    printf("Menu:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - %s - $%.2f\n", i + 1, items[i].name, items[i].description, items[i].price);
    }
}

int get_item_index(const Item items[], int num_items, const char *name) {
    for (int i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void add_item_to_order(Order *order, const Item items[], int num_items, const char *name, int quantity) {
    int item_index = get_item_index(items, num_items, name);
    if (item_index == -1) {
        printf("Error: Item %s not found.\n", name);
        return;
    }

    order->items[order->num_items] = items[item_index];
    order->items[order->num_items].quantity = quantity;
    order->num_items++;
    order->total_price += items[item_index].price * quantity;
}

void print_order(const Order *order) {
    printf("Order:\n");
    for (int i = 0; i < order->num_items; i++) {
        printf("%d. %s - %s - $%.2f - Quantity: %d\n", i + 1, order->items[i].name, order->items[i].description, order->items[i].price, order->items[i].quantity);
    }
    printf("Total: $%.2f\n", order->total_price);
}

int main() {
    // Define the menu items.
    const Item items[] = {
        {"Coffee", "A hot cup of coffee", 2.50},
        {"Tea", "A hot cup of tea", 2.00},
        {"Soda", "A cold can of soda", 1.50},
        {"Water", "A bottle of water", 1.00},
        {"Muffin", "A delicious muffin", 3.00},
        {"Cookie", "A chocolate chip cookie", 2.00},
        {"Brownie", "A fudgy brownie", 2.50},
        {"Cheesecake", "A slice of cheesecake", 4.00},
    };
    const int num_items = sizeof(items) / sizeof(Item);

    // Create a new order.
    Order order = {0};

    // Get the customer's order.
    while (1) {
        char name[MAX_NAME_LENGTH + 1];
        int quantity;

        printf("Enter the name of the item you want to order (or \"q\" to quit): ");
        scanf("%s", name);

        if (strcmp(name, "q") == 0) {
            break;
        }

        printf("Enter the quantity of %s you want to order: ", name);
        scanf("%d", &quantity);

        add_item_to_order(&order, items, num_items, name, quantity);
    }

    // Print the customer's order.
    print_order(&order);

    return 0;
}