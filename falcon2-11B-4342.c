//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_STOCKS 10

struct stock_t {
    char name[50];
    double price;
    double quantity;
};

int main() {
    struct stock_t stocks[NUM_STOCKS];

    int i;

    for (i = 0; i < NUM_STOCKS; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].price = 0.0;
        stocks[i].quantity = 0;
    }

    printf("Enter the name of the stock: ");
    fgets(stocks[0].name, sizeof(stocks[0].name), stdin);

    printf("Enter the current price of the stock: ");
    scanf("%lf", &stocks[0].price);

    printf("Enter the quantity of the stock: ");
    scanf("%lf", &stocks[0].quantity);

    for (i = 1; i < NUM_STOCKS; i++) {
        printf("Enter the name of stock %d: ", i + 1);
        fgets(stocks[i].name, sizeof(stocks[i].name), stdin);

        printf("Enter the current price of stock %d: ", i + 1);
        scanf("%lf", &stocks[i].price);

        printf("Enter the quantity of stock %d: ", i + 1);
        scanf("%lf", &stocks[i].quantity);
    }

    double total_value = 0.0;
    double total_quantity = 0.0;

    for (i = 0; i < NUM_STOCKS; i++) {
        total_value += stocks[i].price * stocks[i].quantity;
        total_quantity += stocks[i].quantity;
    }

    printf("Total value of the stock portfolio: $%.2lf\n", total_value);
    printf("Total quantity of the stock portfolio: %d\n", total_quantity);

    return 0;
}