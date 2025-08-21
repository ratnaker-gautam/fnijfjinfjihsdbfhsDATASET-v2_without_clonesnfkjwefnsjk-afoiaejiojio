//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
    int quantity;
} Stock;

void addStock(Stock stocks[], int numStocks, char* name, double price, int quantity) {
    if (numStocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[numStocks].name, name, MAX_NAME_LENGTH);
    stocks[numStocks].price = price;
    stocks[numStocks].quantity = quantity;

    numStocks++;
}

void removeStock(Stock stocks[], int numStocks, char* name) {
    int i;

    for (i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = 0;
            stocks[i].quantity = 0;
            memset(stocks[i].name, 0, MAX_NAME_LENGTH);

            numStocks--;
            break;
        }
    }
}

void updateStockPrice(Stock stocks[], int numStocks, char* name, double price) {
    int i;

    for (i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = price;
            break;
        }
    }
}

void updateStockQuantity(Stock stocks[], int numStocks, char* name, int quantity) {
    int i;

    for (i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].quantity = quantity;
            break;
        }
    }
}

void displayStocks(Stock stocks[], int numStocks) {
    int i;

    for (i = 0; i < numStocks; i++) {
        printf("%s - Price: $%.2f - Quantity: %d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    addStock(stocks, numStocks, "AAPL", 150.00, 100);
    addStock(stocks, numStocks, "GOOG", 1200.00, 50);
    addStock(stocks, numStocks, "MSFT", 300.00, 200);

    displayStocks(stocks, numStocks);

    updateStockPrice(stocks, numStocks, "AAPL", 160.00);
    updateStockQuantity(stocks, numStocks, "GOOG", 75);

    displayStocks(stocks, numStocks);

    removeStock(stocks, numStocks, "MSFT");

    displayStocks(stocks, numStocks);

    return 0;
}