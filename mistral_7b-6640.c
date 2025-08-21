//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_PRICE 100.0

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    float total;
} Bill;

void add_item(Bill *bill, const char *name, float price, int quantity) {
    if (bill->num_items >= MAX_ITEMS) {
        fprintf(stderr, "Error: Max number of items reached.\n");
        return;
    }
    strcpy(bill->items[bill->num_items].name, name);
    bill->items[bill->num_items].price = price;
    bill->items[bill->num_items].quantity = quantity;
    bill->total += price * quantity;
    bill->num_items++;
}

void print_bill(Bill bill) {
    printf("-------------------------------------------------\n");
    printf("|               Cafeteria Bill                |\n");
    printf("-------------------------------------------------\n");
    printf("| Item            | Price  | Quantity | Total   |\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < bill.num_items; i++) {
        printf("| %-15s | %8.2f | %5d | %8.2f |\n", bill.items[i].name, bill.items[i].price, bill.items[i].quantity, bill.items[i].price * bill.items[i].quantity);
    }
    printf("-------------------------------------------------\n");
    printf("|                 Subtotal: %8.2f |\n", bill.total);
    printf("|                 Discount: %8.2f |\n", bill.total * 0.1); // 10% discount
    printf("|                 Tax: %8.2f |\n", bill.total * 0.05); // 5% tax
    printf("|                ---------------------------|");
    printf("|\n");
    printf("|                 Total: %8.2f |\n", bill.total + bill.total * 0.1 + bill.total * 0.05);
    printf("-------------------------------------------------\n");
}

int main() {
    Bill bill = { 0 };

    add_item(&bill, "Coffee", 1.5, 2);
    add_item(&bill, "Sandwich", 3.5, 1);
    add_item(&bill, "Cake", 2.5, 3);

    print_bill(bill);

    return 0;
}