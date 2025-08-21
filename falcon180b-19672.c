//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 1000

typedef struct {
    char name[50];
    double price;
    int quantity;
} Stock;

void addStock(Stock *stocks, int numStocks, char *name, double price, int quantity) {
    for (int i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = price;
            stocks[i].quantity += quantity;
            return;
        }
    }
    strncpy(stocks[numStocks].name, name, 49);
    stocks[numStocks].price = price;
    stocks[numStocks].quantity = quantity;
    numStocks++;
}

void removeStock(Stock *stocks, int numStocks, char *name) {
    for (int i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            for (int j = i; j < numStocks - 1; j++) {
                strncpy(stocks[j].name, stocks[j + 1].name, 49);
                stocks[j].price = stocks[j + 1].price;
                stocks[j].quantity = stocks[j + 1].quantity;
            }
            numStocks--;
            return;
        }
    }
}

void updatePrice(Stock *stocks, int numStocks, char *name, double price) {
    for (int i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = price;
            return;
        }
    }
}

void updateQuantity(Stock *stocks, int numStocks, char *name, int quantity) {
    for (int i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].quantity += quantity;
            return;
        }
    }
}

void printStocks(Stock *stocks, int numStocks) {
    for (int i = 0; i < numStocks; i++) {
        printf("%s - $%.2f - %d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    addStock(stocks, numStocks, "AAPL", 150.00, 100);
    addStock(stocks, numStocks, "MSFT", 200.00, 50);
    addStock(stocks, numStocks, "GOOG", 1000.00, 25);

    printStocks(stocks, numStocks);

    updatePrice(stocks, numStocks, "AAPL", 160.00);
    updateQuantity(stocks, numStocks, "MSFT", -25);

    printStocks(stocks, numStocks);

    removeStock(stocks, numStocks, "GOOG");

    printStocks(stocks, numStocks);

    return 0;
}