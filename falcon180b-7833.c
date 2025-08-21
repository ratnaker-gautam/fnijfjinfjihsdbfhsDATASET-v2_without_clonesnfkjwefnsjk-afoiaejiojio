//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10
#define MAX_VOLUME_LEN 10
#define MAX_CHANGE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int volume;
    double change;
} Stock;

void addStock(Stock* stocks, int numStocks, char* name, char* symbol, double price, int volume, double change) {
    if (numStocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[numStocks].name, name);
    strcpy(stocks[numStocks].symbol, symbol);
    stocks[numStocks].price = price;
    stocks[numStocks].volume = volume;
    stocks[numStocks].change = change;

    numStocks++;
}

void printStock(Stock stock) {
    printf("%-20s %-10s $%.2f %10d $%.2f\n", stock.name, stock.symbol, stock.price, stock.volume, stock.change);
}

void printStocks(Stock* stocks, int numStocks) {
    printf("Name\tSymbol\tPrice\tVolume\tChange\n");
    for (int i = 0; i < numStocks; i++) {
        printStock(stocks[i]);
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    addStock(stocks, numStocks, "Apple", "AAPL", 145.22, 50000000, 1.22);
    addStock(stocks, numStocks, "Microsoft", "MSFT", 259.97, 30000000, -0.97);
    addStock(stocks, numStocks, "Amazon", "AMZN", 3421.05, 20000000, 21.05);
    addStock(stocks, numStocks, "Google", "GOOG", 2295.89, 15000000, -4.89);
    addStock(stocks, numStocks, "Facebook", "FB", 326.23, 10000000, -1.23);

    printStocks(stocks, numStocks);

    return 0;
}