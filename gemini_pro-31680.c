//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// Define the menu items and their prices
#define ITEM_COFFEE 1
#define ITEM_TEA 2
#define ITEM_CAKE 3
#define ITEM_SANDWICH 4
#define ITEM_SOUP 5
#define ITEM_SALAD 6

float prices[] = {
    1.50, // Coffee
    1.25, // Tea
    2.00, // Cake
    2.50, // Sandwich
    3.00, // Soup
    2.75  // Salad
};

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure of an order item
typedef struct order_item {
    int item_id;
    int quantity;
} order_item;

// Define the structure of an order
typedef struct order {
    order_item items[MAX_ITEMS];
    int num_items;
    float total_price;
} order;

// Function to create a new order
order* create_order() {
    order* new_order = malloc(sizeof(order));
    if (new_order == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for order.\n");
        return NULL;
    }
    new_order->num_items = 0;
    new_order->total_price = 0.0;
    return new_order;
}

// Function to add an item to an order
int add_item_to_order(order* order, int item_id, int quantity) {
    if (order->num_items >= MAX_ITEMS) {
        fprintf(stderr, "Error: Order is full.\n");
        return -1;
    }
    order->items[order->num_items].item_id = item_id;
    order->items[order->num_items].quantity = quantity;
    order->num_items++;
    order->total_price += prices[item_id - 1] * quantity;
    return 0;
}

// Function to print an order
void print_order(order* order) {
    printf("Order summary:\n");
    for (int i = 0; i < order->num_items; i++) {
        printf("Item: %d, Quantity: %d, Price: %.2f\n",
            order->items[i].item_id,
            order->items[i].quantity,
            prices[order->items[i].item_id - 1] * order->items[i].quantity);
    }
    printf("Total price: %.2f\n", order->total_price);
}

// Function to free the memory allocated for an order
void free_order(order* order) {
    free(order);
}

// Main function
int main() {
    // Create a new order
    order* my_order = create_order();
    if (my_order == NULL) {
        return EXIT_FAILURE;
    }

    // Add some items to the order
    add_item_to_order(my_order, ITEM_COFFEE, 2);
    add_item_to_order(my_order, ITEM_CAKE, 1);
    add_item_to_order(my_order, ITEM_SANDWICH, 1);

    // Print the order
    print_order(my_order);

    // Free the memory allocated for the order
    free_order(my_order);

    return EXIT_SUCCESS;
}