//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    float total_price;
} Bill;

void add_item(Bill *bill, char *name, int quantity, float price) {
    if (bill->num_items < MAX_ITEMS) {
        strcpy(bill->items[bill->num_items].name, name);
        bill->items[bill->num_items].quantity = quantity;
        bill->items[bill->num_items].price = price;
        bill->num_items++;
        bill->total_price += quantity * price;
    } else {
        printf("Error: Maximum number of items reached.\n");
    }
}

void print_bill(Bill *bill) {
    printf("Cafe Billing System\n");
    printf("==================\n");
    for (int i = 0; i < bill->num_items; i++) {
        printf("%s x %d = %.2f\n", bill->items[i].name, bill->items[i].quantity, bill->items[i].price * bill->items[i].quantity);
    }
    printf("Total: %.2f\n", bill->total_price);
}

int main() {
    Bill bill;
    bill.num_items = 0;
    bill.total_price = 0.0;

    add_item(&bill, "Coffee", 2, 2.50);
    add_item(&bill, "Tea", 1, 1.50);
    add_item(&bill, "Pastry", 1, 3.00);

    print_bill(&bill);

    return 0;
}