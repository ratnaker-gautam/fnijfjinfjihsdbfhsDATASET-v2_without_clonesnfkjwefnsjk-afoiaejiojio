//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    float price;
} Item;

Item menu[] = {
    {"Cappuccino", 3.50},
    {"Latte", 3.25},
    {"Mocha", 3.75},
    {"Espresso", 2.50},
    {"Americano", 2.75},
    {"Decaf Coffee", 2.95},
    {"Hot Chocolate", 2.25},
    {"Tea", 2.00},
    {"Bagel", 1.50},
    {"Muffin", 1.75},
};

void print_menu() {
    printf("\n----------WELCOME TO C CAFE----------\n");
    printf("------------MENU--------------\n");
    for (int i = 0; i < sizeof(menu) / sizeof(Item); i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

int main() {
    int choice, qty;
    float total = 0.0;
    char order[100];

    print_menu();
    printf("\nEnter your order number: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 11) {
        printf("\nSorry, that's not on our menu! Let's try again.\n");
        main();
    }

    printf("\nHow many %s would you like? ", menu[choice - 1].name);
    scanf("%d", &qty);

    strcpy(order, menu[choice - 1].name);
    strcat(order, "s");

    total += menu[choice - 1].price * qty;

    printf("\n----------ORDER RECEIVED----------\n");
    printf("%s x %d - $%.2f\n", order, qty, menu[choice - 1].price);
    printf("----------TOTAL----------\n$%.2f\n", total);

    printf("\nThank you for choosing C Cafe! Have a great day!\n");

    return 0;
}