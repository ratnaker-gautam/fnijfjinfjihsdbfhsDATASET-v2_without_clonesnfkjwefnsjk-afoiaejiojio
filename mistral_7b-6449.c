//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 20
#define DISCOUNT_THRESHOLD 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Item;

typedef struct {
    int id;
    Item items[MAX_ITEMS];
    int num_items;
    float total;
} Bill;

void add_item(Bill* bill, const char* name, int quantity, float price) {
    if (bill->num_items >= MAX_ITEMS) {
        printf("Bill is full. Cannot add item.\n");
        return;
    }

    strcpy(bill->items[bill->num_items].name, name);
    bill->items[bill->num_items].quantity = quantity;
    bill->items[bill->num_items].price = price;
    bill->num_items++;
    bill->total += quantity * price;
}

void remove_last_item(Bill* bill) {
    if (bill->num_items == 0) {
        printf("Bill is empty.\n");
        return;
    }

    bill->total -= bill->items[bill->num_items - 1].quantity * bill->items[bill->num_items - 1].price;
    bill->num_items--;
}

void print_bill(const Bill* bill) {
    printf("\n---- CAFETERIA BILL ----\n");
    printf("Bill ID: %d\n", bill->id);
    printf("------------------------\n");

    for (int i = 0; i < bill->num_items; i++) {
        printf("%s | %d | %.2f | %.2f\n", bill->items[i].name, bill->items[i].quantity, bill->items[i].price, bill->items[i].price * bill->items[i].quantity);
    }

    printf("------------------------\n");
    printf("Total: %.2f\n", bill->total);
}

void apply_discount(Bill* bill, float discount) {
    bill->total -= bill->total * discount / 100;
}

int main() {
    Bill bill;
    bill.id = 12345;
    bill.num_items = 0;

    add_item(&bill, "Cappuccino", 3, 2.5);
    add_item(&bill, "Sandwich", 1, 5.0);
    add_item(&bill, "Muffin", 2, 1.5);
    add_item(&bill, "Juice", 2, 3.0);

    print_bill(&bill);

    if (bill.total >= DISCOUNT_THRESHOLD) {
        apply_discount(&bill, 10);
        printf("Applied discount of 10%. New total: %.2f\n", bill.total);
    }

    remove_last_item(&bill);
    print_bill(&bill);

    return 0;
}