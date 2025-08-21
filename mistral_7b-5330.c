//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float price;
} Item;

typedef struct {
    int qty[MAX_ITEMS];
    Item items[MAX_ITEMS];
    int num_items;
    float total;
} Bill;

void happy_print(const char* msg) {
    printf("\033[1;32m%s\033[0m\n", msg);
}

void print_item(const Item* item) {
    happy_print(item->name);
    printf(": %.2f\n", item->price);
}

void print_bill(const Bill* bill) {
    happy_print("--- YOUR ORDER ---");
    for (int i = 0; i < bill->num_items; ++i) {
        print_item(&bill->items[i]);
        printf(" x %d\n", bill->qty[i]);
    }
    printf("\n--- TOTAL ---");
    printf(": %.2f\n", bill->total);
}

void add_item(Bill* bill, const char* name, float price, int qty) {
    if (bill->num_items >= MAX_ITEMS) {
        happy_print("Your order is too big! :(");
        return;
    }
    strcpy(bill->items[bill->num_items].name, name);
    bill->items[bill->num_items].price = price;
    bill->qty[bill->num_items] = qty;
    bill->total += price * qty;
    bill->num_items++;
}

int main() {
    Bill my_bill = {0};

    happy_print("Welcome to our happy Cafe! 😊");

    add_item(&my_bill, "Espresso", 2.5, 3);
    add_item(&my_bill, "Cappuccino", 3.5, 2);
    add_item(&my_bill, "Mocha", 3.8, 1);

    print_bill(&my_bill);

    return 0;
}