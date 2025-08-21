//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_ITEMS 50
#define MAX_NAME_LEN 30
#define MAX_QUANTITY 10

// Struct to represent a menu item
typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    int quantity;
} Item;

// Struct to represent the bill
typedef struct {
    int item_count;
    float total;
} Bill;

// Function to initialize an item
void init_item(Item *item) {
    strcpy(item->name, "");
    item->price = 0;
    item->quantity = 0;
}

// Function to initialize a bill
void init_bill(Bill *bill) {
    bill->item_count = 0;
    bill->total = 0;
}

// Function to add an item to the bill
void add_item(Bill *bill, Item item) {
    bill->item_count++;
    bill->total += item.price * item.quantity;
}

// Function to print the menu
void print_menu(Item items[]) {
    printf("\n========== C Cafe ==========\n");
    printf(" Menu\n");
    printf("===========\n");
    for (int i = 0; i < 5; i++) {
        if (items[i].price != 0) {
            printf("%d. %s - %.2f\n", i + 1, items[i].name, items[i].price);
        }
    }
    printf("===========\n");
}

// Function to get an item from the user
void get_item(Item *item) {
    char name[MAX_NAME_LEN];
    int id;
    float price;

    printf("Enter item name: ");
    scanf("%s", name);
    strcpy(item->name, name);

    printf("Enter item ID: ");
    scanf("%d", &id);

    printf("Enter item price: ");
    scanf("%f", &price);
    item->price = price;

    printf("Enter item quantity: ");
    scanf("%d", &item->quantity);
}

// Function to process an order
void process_order(Bill *bill, Item item) {
    printf("You ordered %s for %.2f each, and you ordered %d of them.\n", item.name, item.price, item.quantity);
    add_item(bill, item);
}

// Function to display the bill
void display_bill(Bill bill) {
    printf("\n========== C Cafe Bill ==========\n");
    printf(" Bill\n");
    printf("===========\n");
    printf(" Item count: %d\n", bill.item_count);
    printf(" Total: %.2f\n", bill.total);
}

// Main function
int main() {
    Item items[5];
    Bill bill;

    init_bill(&bill);

    printf("Welcome to C Cafe!\n");
    printf("Please take a moment to view our menu:\n");

    for (int i = 0; i < 5; i++) {
        init_item(&items[i]);
    }

    print_menu(items);

    for (int i = 0; i < 5; i++) {
        if (items[i].price != 0) {
            printf("Item %d is available! Do you want to order it? (y/n)\n", i + 1);
            char choice;
            scanf("%c", &choice);

            if (choice == 'y') {
                printf("Great choice!\n");
                get_item(&items[i]);
                process_order(&bill, items[i]);
            }
        }
    }

    printf("\nHere's your bill:\n");
    display_bill(bill);

    return 0;
}