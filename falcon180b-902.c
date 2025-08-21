//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double price;
    int quantity;
} Stock;

void addStock(Stock* stocks, int size, char* name, char* symbol, double price, int quantity) {
    if (size >= MAX_STOCKS) {
        printf("Error: maximum number of stocks reached!\n");
        return;
    }

    strncpy(stocks[size].name, name, MAX_NAME_LENGTH);
    strncpy(stocks[size].symbol, symbol, MAX_SYMBOL_LENGTH);
    stocks[size].price = price;
    stocks[size].quantity = quantity;

    size++;
}

void removeStock(Stock* stocks, int size, char* symbol) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].name[0] = '\0';
            stocks[i].symbol[0] = '\0';
            stocks[i].price = 0;
            stocks[i].quantity = 0;

            size--;

            return;
        }
    }

    printf("Error: stock not found!\n");
}

void updateStock(Stock* stocks, int size, char* symbol, double price, int quantity) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            stocks[i].quantity = quantity;

            return;
        }
    }

    printf("Error: stock not found!\n");
}

void printStocks(Stock* stocks, int size) {
    int i;

    for (i = 0; i < size; i++) {
        if (stocks[i].name[0]!= '\0') {
            printf("Name: %s\nSymbol: %s\nPrice: $%.2f\nQuantity: %d\n\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
        }
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int size = 0;

    addStock(stocks, size, "Apple", "AAPL", 200.50, 100);
    addStock(stocks, size, "Google", "GOOG", 600.25, 50);
    addStock(stocks, size, "Microsoft", "MSFT", 300.75, 75);

    printStocks(stocks, size);

    removeStock(stocks, size, "GOOG");

    printStocks(stocks, size);

    updateStock(stocks, size, "AAPL", 210.00, 75);

    printStocks(stocks, size);

    return 0;
}