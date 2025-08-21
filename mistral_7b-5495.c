//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    float total;
} Bill;

void add_item(Bill *bill, const char *name, float price, int quantity) {
    if (bill->num_items >= MAX_ITEMS) {
        printf("Error: Bill has reached its maximum capacity.\n");
        return;
    }

    strcpy(bill->items[bill->num_items].name, name);
    bill->items[bill->num_items].price = price;
    bill->items[bill->num_items].price *= quantity;
    bill->num_items++;

    bill->total += bill->items[bill->num_items - 1].price;
}

void display_bill(const Bill *bill) {
    printf("\n--- YOUR BILL ---\n");
    for (int i = 0; i < bill->num_items; ++i) {
        printf("%d. %s: $%.2f\n", i + 1, bill->items[i].name, bill->items[i].price);
    }
    printf("\n--- TOTAL ---");
    printf("\n$%.2f\n", bill->total);
}

int main() {
    Bill bill = {0};

    const Item menu[] = {
        {"Americano", 2.50f},
        {"Espresso", 1.50f},
        {"Latte", 3.50f},
        {"Cappuccino", 3.00f},
        {"Mocha", 3.75f},
        {"Macchiato", 2.25f}
    };

    char command[10];
    int quantity;
    char name[MAX_NAME_LENGTH];
    float price;

    while (1) {
        printf("\n-- MENU --\n");
        for (int i = 0; i < sizeof(menu) / sizeof(Item); ++i) {
            printf("%d. %s: $%.2f\n", i + 1, menu[i].name, menu[i].price);
        }

        printf("\n-- COMMAND --\nEnter 'ADD' to add an item, 'DISPLAY' to show the bill, or 'QUIT' to leave the café: ");
        scanf("%s", command);

        if (strcmp(command, "QUIT") == 0) {
            break;
        } else if (strcmp(command, "ADD") == 0) {
            printf("\n-- ADD ITEM --\nEnter the item number: ");
            int item_num;
            scanf("%d", &item_num);

            if (item_num <= 0 || item_num > sizeof(menu) / sizeof(Item)) {
                printf("Invalid item number.\n");
                continue;
            }

            strcpy(name, menu[item_num - 1].name);
            price = menu[item_num - 1].price;

            printf("\n-- QUANTITY --\nEnter the quantity: ");
            scanf("%d", &quantity);

            add_item(&bill, name, price, quantity);

        } else if (strcmp(command, "DISPLAY") == 0) {
            display_bill(&bill);
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}