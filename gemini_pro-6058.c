//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Item Structure
typedef struct Item {
    int id;
    char name[50];
    float price;
    int quantity;
} Item;

// Bill Structure
typedef struct Bill {
    int bill_id;
    char customer_name[50];
    char date[50];
    int num_items;
    Item items[50];
    float total_amount;
} Bill;

// Function to create a new item
Item create_item(int id, char *name, float price, int quantity) {
    Item item;
    item.id = id;
    strcpy(item.name, name);
    item.price = price;
    item.quantity = quantity;
    return item;
}

// Function to create a new bill
Bill create_bill(int bill_id, char *customer_name, char *date, int num_items, Item *items) {
    Bill bill;
    bill.bill_id = bill_id;
    strcpy(bill.customer_name, customer_name);
    strcpy(bill.date, date);
    bill.num_items = num_items;
    for (int i = 0; i < num_items; i++) {
        bill.items[i] = items[i];
    }
    bill.total_amount = 0;
    return bill;
}

// Function to calculate the total amount of the bill
void calculate_total_amount(Bill *bill) {
    for (int i = 0; i < bill->num_items; i++) {
        bill->total_amount += bill->items[i].price * bill->items[i].quantity;
    }
}

// Function to print the bill
void print_bill(Bill bill) {
    printf("Bill ID: %d\n", bill.bill_id);
    printf("Customer Name: %s\n", bill.customer_name);
    printf("Date: %s\n", bill.date);
    printf("---------------------------------------------------------\n");
    printf("Item ID\tItem Name\tPrice\tQuantity\tTotal\n");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < bill.num_items; i++) {
        printf("%d\t%s\t%.2f\t%d\t%.2f\n", bill.items[i].id, bill.items[i].name, bill.items[i].price, bill.items[i].quantity, bill.items[i].price * bill.items[i].quantity);
    }
    printf("---------------------------------------------------------\n");
    printf("Total Amount: %.2f\n", bill.total_amount);
}

// Main function
int main() {
    // Create a new item
    Item item1 = create_item(1, "Coffee", 10.0f, 2);
    Item item2 = create_item(2, "Tea", 5.0f, 3);

    // Create an array of items
    Item items[] = {item1, item2};

    // Create a new bill
    Bill bill = create_bill(1, "John Doe", "2022-03-08", 2, items);

    // Calculate the total amount of the bill
    calculate_total_amount(&bill);

    // Print the bill
    print_bill(bill);

    return 0;
}