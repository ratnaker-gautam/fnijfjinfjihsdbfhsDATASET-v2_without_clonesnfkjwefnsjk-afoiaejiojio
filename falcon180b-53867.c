//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_PRICE 9999.99

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    double price;
} item_t;

int num_items = 0;
item_t items[MAX_ITEMS];

void add_item(char *name, char *description, double price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: maximum number of items reached.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    strcpy(items[num_items].description, description);
    items[num_items].price = price;

    num_items++;
}

void print_menu() {
    printf("Menu:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - $%.2f - %s\n", i + 1, items[i].name, items[i].price, items[i].description);
    }
}

void place_order(int customer_id, char *name) {
    printf("Order placed by customer %d (%s)\n", customer_id, name);

    for (int i = 0; i < num_items; i++) {
        printf("Item %d added to order: %s - $%.2f - %s\n", i + 1, items[i].name, items[i].price, items[i].description);
    }

    double total_price = 0;
    for (int i = 0; i < num_items; i++) {
        total_price += items[i].price;
    }

    printf("Total price: $%.2f\n", total_price);
}

int main() {
    // Add items to the menu
    add_item("Coffee", "A hot beverage made from roasted coffee beans.", 2.99);
    add_item("Tea", "A hot beverage made by steeping tea leaves in water.", 1.99);
    add_item("Muffin", "A small baked good, often sweetened.", 1.50);
    add_item("Bagel", "A round bread roll with a hole in the middle.", 1.75);

    // Print the menu
    print_menu();

    // Place an order
    place_order(1, "John");

    return 0;
}