//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} Item;

typedef struct {
    int id;
    Item items[MAX_ITEMS];
    int num_items;
    float total;
} Bill;

void get_item_name(char *name, int item_id) {
    static const char *item_names[] = {
        "Espresso", "Cappuccino", "Latte", "Mocha", "Americano",
        "Macchiato", "Caffe Mocha", "Caffe Latte", "Caffe Americano",
        "Decaf Espresso", "Decaf Cappuccino", "Decaf Latte",
        "Decaf Mocha", "Decaf Americano", "Decaf Macchiato",
        "Chai Tea", "Mint Tea", "Green Tea", "Black Tea", "Herbal Tea"
    };

    strcpy(name, item_names[item_id]);
}

void add_item(Bill *bill, int item_id, int quantity) {
    Item *item = &bill->items[bill->num_items];

    get_item_name(item->name, item_id);
    item->quantity = quantity;
    item->price = (item_id < 10) ? 2.0 : 3.0;

    bill->num_items++;
    bill->total += item->price * item->quantity;
}

void print_bill(const Bill *bill) {
    printf("\nBILL\n------\n");
    printf("ID: %d\n", bill->id);
    printf("-----------------------------------\n");
    printf("| Item          | Quantity | Price | Total |\n");
    printf("-------------------------------------");
    printf("-------------------------------------");
    printf("-------------------------------------");
    printf("-------------------------------------\n");

    for (int i = 0; i < bill->num_items; i++) {
        printf("| %-15s | %-10d | %.2f | %.2f |\n", bill->items[i].name, bill->items[i].quantity, bill->items[i].price, bill->items[i].price * bill->items[i].quantity);
    }

    printf("-------------------------------------");
    printf("-------------------------------------");
    printf("-------------------------------------");
    printf("-------------------------------------\n");
    printf("| Total          |              | %.2f |\n", bill->total);
}

int main() {
    Bill bill = { 0 };
    bill.id = 123;

    add_item(&bill, 1, 2);
    add_item(&bill, 5, 1);
    add_item(&bill, 11, 3);

    print_bill(&bill);

    return 0;
}