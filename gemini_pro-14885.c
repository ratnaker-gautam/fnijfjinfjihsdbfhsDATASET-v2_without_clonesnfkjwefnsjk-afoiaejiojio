//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>

struct item {
    char name[50];
    int quantity;
    float price;
};

struct bill {
    int num_items;
    struct item items[100];
    float total_price;
};

void add_item(struct bill *bill, char *name, int quantity, float price) {
    if (bill->num_items == 100) {
        printf("Error: Cannot add more items to the bill.\n");
        return;
    }

    strcpy(bill->items[bill->num_items].name, name);
    bill->items[bill->num_items].quantity = quantity;
    bill->items[bill->num_items].price = price;

    bill->num_items++;
    bill->total_price += quantity * price;
}

void print_bill(struct bill *bill) {
    printf("Cafe Billing System\n");
    printf("===================\n");

    for (int i = 0; i < bill->num_items; i++) {
        printf("%d. %s x%d = %.2f\n", i+1, bill->items[i].name, bill->items[i].quantity, bill->items[i].quantity * bill->items[i].price);
    }

    printf("Total: %.2f\n", bill->total_price);
}

int main() {
    struct bill bill;
    bill.num_items = 0;
    bill.total_price = 0.0;

    add_item(&bill, "Coffee", 1, 2.50);
    add_item(&bill, "Tea", 2, 1.50);
    add_item(&bill, "Cake", 1, 4.00);

    print_bill(&bill);

    return 0;
}