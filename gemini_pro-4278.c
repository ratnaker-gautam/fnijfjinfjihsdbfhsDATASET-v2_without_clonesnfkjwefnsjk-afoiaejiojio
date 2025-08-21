//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 100

// Item struct
typedef struct {
    char name[MAX_NAME_LEN];
    char desc[MAX_DESC_LEN];
    float price;
    int quantity;
    float total_price;
} Item;

// Bill struct
typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    float total_price;
} Bill;

// Function to create a new bill
Bill *create_bill() {
    Bill *bill = malloc(sizeof(Bill));
    if (bill == NULL) {
        fprintf(stderr, "Error: Out of memory!\n");
        exit(1);
    }
    bill->num_items = 0;
    bill->total_price = 0;
    return bill;
}

// Function to add an item to the bill
void add_item(Bill *bill, Item *item) {
    if (bill->num_items >= MAX_ITEMS) {
        fprintf(stderr, "Error: Bill is full!\n");
        return;
    }
    bill->items[bill->num_items] = *item;
    bill->num_items++;
    bill->total_price += item->price * item->quantity;
}

// Function to remove an item from the bill
void remove_item(Bill *bill, int index) {
    if (index < 0 || index >= bill->num_items) {
        fprintf(stderr, "Error: Invalid index!\n");
        return;
    }
    for (int i = index + 1; i < bill->num_items; i++) {
        bill->items[i - 1] = bill->items[i];
    }
    bill->num_items--;
    bill->total_price -= bill->items[index].price * bill->items[index].quantity;
}

// Function to print the bill
void print_bill(Bill *bill) {
    printf("Bill:\n\n");
    printf("Item Name\tDescription\tQuantity\tPrice\tTotal Price\n");
    for (int i = 0; i < bill->num_items; i++) {
        printf("%s\t\t%s\t\t%d\t\t%f\t%f\n", bill->items[i].name, bill->items[i].desc, bill->items[i].quantity, bill->items[i].price, bill->items[i].total_price);
    }
    printf("\nTotal: %f\n", bill->total_price);
}

// Main function
int main() {
    // Create a new bill
    Bill *bill = create_bill();

    // Add some items to the bill
    Item item1 = {"Latte", "A hot and creamy coffee drink made with espresso and steamed milk.", 3.50, 2, 7.00};
    add_item(bill, &item1);
    Item item2 = {"Cappuccino", "A coffee drink made with espresso, steamed milk, and a layer of foamed milk.", 4.00, 1, 4.00};
    add_item(bill, &item2);
    Item item3 = {"Croissant", "A buttery and flaky pastry.", 2.50, 1, 2.50};
    add_item(bill, &item3);
    Item item4 = {"Muffin", "A sweet and fluffy baked good.", 1.50, 2, 3.00};
    add_item(bill, &item4);

    // Remove an item from the bill
    remove_item(bill, 2);

    // Print the bill
    print_bill(bill);

    // Free the bill
    free(bill);

    return 0;
}