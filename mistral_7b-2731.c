//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LEN 30
#define MAX_QUANTITY 10

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    int quantity;
} Item;

Item menu[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(menu[num_items].name, name);
    menu[num_items].price = price;
    menu[num_items].quantity = 0;
    num_items++;
}

void remove_item(int index) {
    if (index < 0 || index >= num_items) {
        printf("Error: Invalid index.\n");
        return;
    }

    num_items--;
    memmove(&menu[index], &menu[index + 1], (num_items - index) * sizeof(Item));
}

void print_menu() {
    printf("\n--------MENU---------\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - %.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("---------------------\n");
}

void order_item(int index, int quantity) {
    if (index < 0 || index >= num_items) {
        printf("Error: Invalid index.\n");
        return;
    }

    menu[index].quantity += quantity;
}

void calculate_bill() {
    float total_bill = 0.0;

    printf("\n------BILL-------\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - %.2f x %d = %.2f\n", menu[i].name, menu[i].price, menu[i].quantity, menu[i].price * menu[i].quantity);
        total_bill += menu[i].price * menu[i].quantity;
    }

    printf("------------------\nTotal Bill: %.2f", total_bill);
}

int main() {
    add_item("Cappuccino", 3.50);
    add_item("Latte", 3.00);
    add_item("Espresso", 2.50);

    print_menu();

    order_item(0, 2);
    order_item(1, 3);
    order_item(2, 1);

    calculate_bill();

    remove_item(0);

    calculate_bill();

    return 0;
}