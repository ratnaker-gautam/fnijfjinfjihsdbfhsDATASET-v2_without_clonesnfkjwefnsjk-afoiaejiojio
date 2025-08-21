//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: portable
// cafe_billing.c

#include <stdio.h>
#include <stdlib.h>

// Define the menu items
enum MenuItem {
    BLACK_COFFEE = 1,
    LATTE,
    ESPRESSO,
    CAPPUCCINO,
    MACCHIATO,
    MILK,
    SOY_MILK,
    TEA,
    CHOCOLATE_MOCHA,
    CARAMEL_MACCHIATO,
    CARAMEL_LATTE
};

// Define the prices
const int prices[] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11
};

// Define the discounts
const int discounts[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

// Define the menu
struct Menu {
    char *name;
    int price;
    int discount;
};

// Define the billing system
struct Billing {
    int total_cost;
    int total_discount;
};

// Function to calculate the total cost and discount
void calculate_total_cost(struct Billing *billing, struct Menu *menu, int quantity) {
    billing->total_cost = prices[menu->price] * quantity;
    billing->total_discount = billing->total_cost - (billing->total_cost * discounts[menu->discount] / 100);
}

// Function to print the bill
void print_bill(struct Billing *billing, struct Menu *menu, int quantity) {
    printf("============================================\n");
    printf("Menu Item: %s\n", menu->name);
    printf("Quantity: %d\n", quantity);
    printf("Price: %d\n", prices[menu->price]);
    printf("Discount: %d\n", discounts[menu->discount]);
    printf("Total Cost: %d\n", billing->total_cost);
    printf("Total Discount: %d\n", billing->total_discount);
    printf("============================================\n");
}

int main() {
    // Initialize the menu
    struct Menu menu[10];
    menu[0].name = "Black Coffee";
    menu[0].price = BLACK_COFFEE;
    menu[0].discount = 0;
    menu[1].name = "Latte";
    menu[1].price = LATTE;
    menu[1].discount = 10;
    menu[2].name = "Espresso";
    menu[2].price = ESPRESSO;
    menu[2].discount = 15;
    menu[3].name = "Cappuccino";
    menu[3].price = CAPPUCCINO;
    menu[3].discount = 20;
    menu[4].name = "Macchiato";
    menu[4].price = MACCHIATO;
    menu[4].discount = 25;
    menu[5].name = "Milk";
    menu[5].price = MILK;
    menu[5].discount = 30;
    menu[6].name = "Soy Milk";
    menu[6].price = SOY_MILK;
    menu[6].discount = 35;
    menu[7].name = "Tea";
    menu[7].price = TEA;
    menu[7].discount = 40;
    menu[8].name = "Chocolate Mocha";
    menu[8].price = CHOCOLATE_MOCHA;
    menu[8].discount = 45;
    menu[9].name = "Caramel Macchiato";
    menu[9].price = CARAMEL_MACCHIATO;
    menu[9].discount = 50;

    // Initialize the billing system
    struct Billing billing;
    billing.total_cost = 0;
    billing.total_discount = 0;

    // Calculate the total cost and discount
    calculate_total_cost(&billing, &menu[0], 2);

    // Print the bill
    print_bill(&billing, &menu[0], 2);

    return 0;
}