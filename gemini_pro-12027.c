//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#define MAX_ITEMS 100

// Item structure
typedef struct {
    int id;
    char* name;
    float price;
    int quantity;
} Item;

// Order structure
typedef struct {
    int id;
    int table_number;
    Item items[MAX_ITEMS];
    int num_items;
    float total_price;
} Order;

// Initialize the menu
void init_menu(Item items[]) {
    items[0] = (Item) {1, "Cappuccino", 2.50, 0};
    items[1] = (Item) {2, "Latte", 3.00, 0};
    items[2] = (Item) {3, "Espresso", 1.50, 0};
    items[3] = (Item) {4, "Americano", 2.00, 0};
    items[4] = (Item) {5, "Hot Chocolate", 2.50, 0};
    items[5] = (Item) {6, "Tea", 1.00, 0};
    items[6] = (Item) {7, "Croissant", 1.50, 0};
    items[7] = (Item) {8, "Muffin", 2.00, 0};
    items[8] = (Item) {9, "Scone", 2.50, 0};
    items[9] = (Item) {10, "Biscuit", 1.00, 0};
}

// Print the menu
void print_menu(Item items[]) {
    for (int i = 0; i < 10; i++) {
        printf("%d. %s - $%.2f\n", items[i].id, items[i].name, items[i].price);
    }
}

// Take an order
Order* take_order(Item items[]) {
    Order* order = (Order*) malloc(sizeof(Order));
    order->id = rand(); // Generate a random order ID
    printf("Enter table number: ");
    scanf("%d", &order->table_number);
    printf("Enter the item ID and quantity (0 to exit):\n");
    int item_id, quantity;
    while (1) {
        printf("Item ID: ");
        scanf("%d", &item_id);
        if (item_id == 0) {
            break;
        }
        printf("Quantity: ");
        scanf("%d", &quantity);
        for (int i = 0; i < 10; i++) {
            if (items[i].id == item_id) {
                order->items[order->num_items] = items[i];
                order->items[order->num_items].quantity = quantity;
                order->num_items++;
                break;
            }
        }
    }
    order->total_price = 0.0;
    for (int i = 0; i < order->num_items; i++) {
        order->total_price += order->items[i].price * order->items[i].quantity;
    }
    return order;
}

// Print an order
void print_order(Order* order) {
    printf("Order ID: %d\n", order->id);
    printf("Table number: %d\n", order->table_number);
    printf("Items:\n");
    for (int i = 0; i < order->num_items; i++) {
        printf("%d. %s - $%.2f x %d\n", order->items[i].id, order->items[i].name, order->items[i].price, order->items[i].quantity);
    }
    printf("Total price: $%.2f\n", order->total_price);
}

// Process an order
void process_order(Order* order) {
    // Simulate making the drinks and food
    printf("Processing order...\n");
    sleep(1);
    printf("Order processed.\n");
}

// Main function
int main() {
    // Initialize the menu
    Item items[MAX_ITEMS];
    init_menu(items);

    // Print the menu
    print_menu(items);

    // Take an order
    Order* order = take_order(items);

    // Print the order
    print_order(order);

    // Process the order
    process_order(order);

    return 0;
}