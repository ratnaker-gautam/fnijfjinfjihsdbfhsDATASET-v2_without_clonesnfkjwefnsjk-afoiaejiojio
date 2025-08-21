//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    char customerName[50];
    MenuItem items[10];
    int numItems;
    float total;
} Bill;

void addItemToBill(Bill *bill, MenuItem item) {
    bill->items[bill->numItems++] = item;
}

void printMenu() {
    printf("------------------------------------------------------\n");
    printf("|                   CAFE MENU                          |\n");
    printf("------------------------------------------------------\n");
    printf("| %-20s | %-10s | %-10s |\n", "Item", "Price", "Quantity");
    printf("------------------------------------------------------\n");

    MenuItem menuItems[3] = {
        {"Cappuccino", 3.50, 0},
        {"Latte", 3.25, 0},
        {"Espresso", 2.75, 0}
    };

    for (int i = 0; i < 3; i++) {
        printf("| %-20s | $%.2f | %-10d |\n", menuItems[i].name, menuItems[i].price, menuItems[i].quantity);
    }

    printf("------------------------------------------------------\n");
}

int main() {
    Bill bill;
    strcpy(bill.customerName, "John Doe");
    bill.numItems = 0;

    printMenu();

    MenuItem item;
    while (1) {
        printf("Enter the name of the item you want to order: ");
        scanf("%s", item.name);

        if (strcmp(item.name, "exit") == 0) {
            break;
        }

        printf("Enter the price of the item: ");
        scanf("%f", &item.price);
        printf("Enter the quantity of the item: ");
        scanf("%d", &item.quantity);

        addItemToBill(&bill, item);
    }

    printf("\n------------------------------------------------------\n");
    printf("|                 YOUR BILL                           |\n");
    printf("------------------------------------------------------\n");
    printf("| %-20s | %-10s | %-10s | %-10s |\n", "Item", "Price", "Quantity", "Total");
    printf("------------------------------------------------------\n");

    for (int i = 0; i < bill.numItems; i++) {
        printf("| %-20s | $%.2f | %-10d | $%.2f |\n", bill.items[i].name, bill.items[i].price, bill.items[i].quantity, bill.items[i].price * bill.items[i].quantity);
        bill.total += bill.items[i].price * bill.items[i].quantity;
    }

    printf("------------------------------------------------------\n");
    printf("|                  TOTAL                            |\n");
    printf("------------------------------------------------------\n");
    printf("| %-20s | $%.2f |\n", "Total", bill.total);
    printf("------------------------------------------------------\n");

    return 0;
}