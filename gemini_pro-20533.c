//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

struct item {
    char name[50];
    float price;
    int quantity;
};

struct bill {
    char customer_name[50];
    char date[20];
    struct item items[100];
    int num_items;
    float total_price;
};

void add_item(struct bill *bill, struct item item) {
    bill->items[bill->num_items] = item;
    bill->num_items++;
    bill->total_price += item.price * item.quantity;
}

void print_bill(struct bill bill) {
    printf("Customer Name: %s\n", bill.customer_name);
    printf("Date: %s\n", bill.date);
    printf("Items:\n");
    for (int i = 0; i < bill.num_items; i++) {
        printf("%s\t%.2f\t%d\n", bill.items[i].name, bill.items[i].price, bill.items[i].quantity);
    }
    printf("Total Price: %.2f\n", bill.total_price);
}

int main() {
    struct bill bill;
    strcpy(bill.customer_name, "John Doe");
    strcpy(bill.date, "2022-05-25");

    struct item item1;
    strcpy(item1.name, "Coffee");
    item1.price = 2.50;
    item1.quantity = 2;
    add_item(&bill, item1);

    struct item item2;
    strcpy(item2.name, "Tea");
    item2.price = 1.50;
    item2.quantity = 1;
    add_item(&bill, item2);

    struct item item3;
    strcpy(item3.name, "Muffin");
    item3.price = 3.00;
    item3.quantity = 3;
    add_item(&bill, item3);

    print_bill(bill);

    return 0;
}