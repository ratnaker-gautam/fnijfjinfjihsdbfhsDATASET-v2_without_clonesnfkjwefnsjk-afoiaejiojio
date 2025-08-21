//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMPANIES 100
#define MAX_STOCK_NAME_LENGTH 20
#define MAX_STOCK_SYMBOL_LENGTH 10

typedef struct {
    char name[MAX_STOCK_NAME_LENGTH];
    char symbol[MAX_STOCK_SYMBOL_LENGTH];
    double price;
    int volume;
} Stock;

Stock stocks[MAX_COMPANIES];
int numStocks = 0;

void addStock(char* name, char* symbol, double price, int volume) {
    if (numStocks >= MAX_COMPANIES) {
        printf("Error: Cannot add more than %d stocks.\n", MAX_COMPANIES);
        return;
    }
    strcpy(stocks[numStocks].name, name);
    strcpy(stocks[numStocks].symbol, symbol);
    stocks[numStocks].price = price;
    stocks[numStocks].volume = volume;
    numStocks++;
}

void displayStocks() {
    printf("Name\tSymbol\tPrice\tVolume\n");
    for (int i = 0; i < numStocks; i++) {
        printf("%s\t%s\t%.2f\t%d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].volume);
    }
}

void searchStock(char* symbol) {
    int index = -1;
    for (int i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Stock not found.\n");
    } else {
        printf("Name: %s\nSymbol: %s\nPrice: %.2f\nVolume: %d\n", stocks[index].name, stocks[index].symbol, stocks[index].price, stocks[index].volume);
    }
}

int main() {
    addStock("Apple Inc.", "AAPL", 143.38, 50000);
    addStock("Microsoft Corporation", "MSFT", 259.97, 30000);
    addStock("Amazon.com Inc.", "AMZN", 3355.04, 20000);
    addStock("Tesla Inc.", "TSLA", 643.38, 10000);
    displayStocks();
    searchStock("AAPL");
    searchStock("GOOG");
    return 0;
}