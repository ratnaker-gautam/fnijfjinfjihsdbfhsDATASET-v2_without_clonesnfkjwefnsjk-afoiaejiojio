//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_STOCKS 50
#define MAX_HISTORY 1000

typedef struct {
    char symbol[10];
    double price;
    int historyIndex;
} Stock;

Stock stocks[MAX_STOCKS];
double history[MAX_HISTORY];
int historyIndex = 0;

void addStock(char* symbol, double price) {
    for(int i=0; i<MAX_STOCKS; i++) {
        if(stocks[i].symbol[0] == '\0') {
            strcpy(stocks[i].symbol, symbol);
            stocks[i].price = price;
            stocks[i].historyIndex = 0;
            return;
        }
    }
    printf("Error: Maximum number of stocks reached.\n");
}

void updateStock(char* symbol, double price) {
    for(int i=0; i<MAX_STOCKS; i++) {
        if(strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            return;
        }
    }
    printf("Error: Stock not found.\n");
}

void addHistory(double price) {
    if(historyIndex == MAX_HISTORY) {
        printf("Error: Maximum history size reached.\n");
        return;
    }
    history[historyIndex++] = price;
}

void printStock(int index) {
    if(index < 0 || index >= MAX_STOCKS) {
        printf("Error: Invalid stock index.\n");
        return;
    }
    printf("Symbol: %s\n", stocks[index].symbol);
    printf("Price: $%.2f\n", stocks[index].price);
    printf("History:\n");
    for(int i=stocks[index].historyIndex; i<historyIndex; i++) {
        printf("$%.2f\n", history[i]);
    }
}

void printAllStocks() {
    printf("Stocks:\n");
    for(int i=0; i<MAX_STOCKS; i++) {
        if(stocks[i].symbol[0]!= '\0') {
            printStock(i);
        }
    }
}

int main() {
    addStock("AAPL", 150.00);
    addStock("MSFT", 200.00);
    addStock("GOOG", 1000.00);

    updateStock("AAPL", 160.00);

    addHistory(150.00);
    addHistory(200.00);
    addHistory(1000.00);

    printAllStocks();

    return 0;
}