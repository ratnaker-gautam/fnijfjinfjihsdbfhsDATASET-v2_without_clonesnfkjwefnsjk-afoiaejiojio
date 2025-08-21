//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int numStocks = 0;

void addStock(Stock* stock) {
    if (numStocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached\n");
        return;
    }
    strcpy(stocks[numStocks].name, stock->name);
    strcpy(stocks[numStocks].symbol, stock->symbol);
    stocks[numStocks].price = stock->price;
    stocks[numStocks].quantity = stock->quantity;
    numStocks++;
}

void removeStock(char* symbol) {
    int i;
    for (i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            numStocks--;
            while (i < numStocks) {
                stocks[i] = stocks[i + 1];
                i++;
            }
            break;
        }
    }
}

void updateStock(Stock* stock) {
    int i;
    for (i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].symbol, stock->symbol) == 0) {
            stocks[i].price = stock->price;
            stocks[i].quantity = stock->quantity;
            break;
        }
    }
}

void printStocks() {
    int i;
    for (i = 0; i < numStocks; i++) {
        printf("Name: %s\nSymbol: %s\nPrice: $%.2f\nQuantity: %d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    Stock apple = {"Apple Inc.", "AAPL", 145.52, 100};
    addStock(&apple);

    Stock amazon = {"Amazon.com Inc.", "AMZN", 3456.78, 50};
    addStock(&amazon);

    printStocks();

    Stock updatedApple = {"Apple Inc.", "AAPL", 146.52, 200};
    updateStock(&updatedApple);

    removeStock("AAPL");

    printStocks();

    return 0;
}