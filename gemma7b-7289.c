//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCK 10

typedef struct Stock {
    char name[20];
    int price;
    int quantity;
} Stock;

void updateStock(Stock *stock, int newPrice) {
    stock->price = newPrice;
}

void printStock(Stock *stock) {
    printf("Name: %s, Price: %d, Quantity: %d\n", stock->name, stock->price, stock->quantity);
}

int main() {
    Stock stocks[MAX_STOCK];

    // Initialize stocks
    for (int i = 0; i < MAX_STOCK; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].price = 0;
        stocks[i].quantity = 0;
    }

    // Add some sample stocks
    strcpy(stocks[0].name, "Gold");
    stocks[0].price = 1000;
    stocks[0].quantity = 100;

    strcpy(stocks[1].name, "Silver");
    stocks[1].price = 800;
    stocks[1].quantity = 50;

    strcpy(stocks[2].name, "Iron");
    stocks[2].price = 600;
    stocks[2].quantity = 20;

    // Print the stock list
    for (int i = 0; i < MAX_STOCK; i++) {
        printStock(&stocks[i]);
    }

    // Update the price of Gold
    updateStock(&stocks[0], 1100);

    // Print the updated stock list
    for (int i = 0; i < MAX_STOCK; i++) {
        printStock(&stocks[i]);
    }

    return 0;
}