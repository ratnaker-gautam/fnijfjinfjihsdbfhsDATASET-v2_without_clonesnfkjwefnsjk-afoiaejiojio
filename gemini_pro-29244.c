//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_STOCK_NAME_LENGTH 32
#define MAX_STOCK_PRICE_LENGTH 16

typedef struct {
    char name[MAX_STOCK_NAME_LENGTH];
    double price;
    time_t last_updated;
} stock_t;

int main() {
    stock_t stocks[MAX_STOCKS];
    int num_stocks = 0;

    // Initialize the stocks array with some sample data
    strcpy(stocks[0].name, "Apple Inc.");
    stocks[0].price = 123.45;
    stocks[0].last_updated = time(NULL);

    strcpy(stocks[1].name, "Microsoft Corporation");
    stocks[1].price = 98.76;
    stocks[1].last_updated = time(NULL);

    strcpy(stocks[2].name, "Amazon.com, Inc.");
    stocks[2].price = 112.34;
    stocks[2].last_updated = time(NULL);

    // Get the number of stocks from the user
    printf("Enter the number of stocks you want to track: ");
    scanf("%d", &num_stocks);

    // Get the stocks from the user
    for (int i = 0; i < num_stocks; i++) {
        printf("Enter the name of stock %d: ", i + 1);
        scanf("%s", stocks[i].name);

        printf("Enter the price of stock %d: ", i + 1);
        scanf("%lf", &stocks[i].price);

        stocks[i].last_updated = time(NULL);
    }

    // Print the stocks
    printf("\nHere is a list of the stocks you are tracking:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f\n", stocks[i].name, stocks[i].price);
    }

    // Update the stocks
    for (int i = 0; i < num_stocks; i++) {
        // Simulate a random price change
        stocks[i].price += (rand() % 10) * 0.1;

        stocks[i].last_updated = time(NULL);
    }

    // Print the updated stocks
    printf("\nHere is a list of the updated stocks:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f\n", stocks[i].name, stocks[i].price);
    }

    return 0;
}