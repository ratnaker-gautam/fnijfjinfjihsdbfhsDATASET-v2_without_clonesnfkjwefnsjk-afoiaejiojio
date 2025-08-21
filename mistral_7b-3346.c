//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int price;
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int total;
} Bill;

void add_item(Bill *bill, const char *name, int price, int quantity) {
    if (bill->total + price * quantity > 1000) {
        printf("Error: Bill limit exceeded.\n");
        return;
    }

    strcpy(bill->items[bill->total].name, name);
    bill->items[bill->total].price = price;
    bill->items[bill->total].quantity = quantity;
    bill->total += price * quantity;
}

void print_bill(const Bill *bill) {
    printf("********************\n");
    printf(" Cafe Billing System\n");
    printf("********************\n");
    printf("\n");
    printf("| %-20s | %-10s | %-10s | %-10s |\n", "Item Name", "Price", "Quantity", "Total");
    printf("----------------------------------------\n");

    for (int i = 0; i < bill->total; i++) {
        printf("| %-20s | %-10d | %-10d | %-10d |\n", bill->items[i].name, bill->items[i].price,
               bill->items[i].quantity, bill->items[i].price * bill->items[i].quantity);
    }

    printf("----------------------------------------\n");
    printf("|                                      |\n");
    printf("| Total: %-10d                          |\n", bill->total);
    printf("----------------------------------------\n");
}

int main() {
    Bill bill = {0};

    add_item(&bill, "Cappuccino", 3, 2);
    add_item(&bill, "Latte", 4, 3);
    add_item(&bill, "Espresso", 2, 5);

    print_bill(&bill);

    return 0;
}