//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_NAME_LENGTH 50
#define MAX_PRICE_DIGITS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
    int quantity;
} Stock;

void generate_random_stock(Stock* stock) {
    srand(time(NULL));
    sprintf(stock->name, "Stock %d", rand() % 1000);
    stock->price = rand() % 1000 * 0.01;
    stock->quantity = rand() % 1000;
}

void print_stock(const Stock* stock) {
    printf("Name: %s\n", stock->name);
    printf("Price: $%.2f\n", stock->price);
    printf("Quantity: %d\n", stock->quantity);
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    while (num_stocks < MAX_STOCKS) {
        Stock new_stock;
        generate_random_stock(&new_stock);

        for (int i = 0; i < num_stocks; i++) {
            if (strcmp(stocks[i].name, new_stock.name) == 0) {
                // Duplicate stock name found, generate a new one
                continue;
            }
        }

        // Add the new stock to the array
        stocks[num_stocks++] = new_stock;
    }

    // Print the list of stocks
    printf("Stock Market Tracker\n");
    printf("=====================\n");
    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }

    return 0;
}