//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_HISTORY 1000

typedef struct {
    char name[20];
    double price;
} Stock;

typedef struct {
    time_t date;
    double price;
} PriceHistory;

Stock stocks[MAX_STOCKS];
PriceHistory history[MAX_HISTORY];
int numStocks = 0;
int numHistory = 0;

void addStock(char* name, double price) {
    if (numStocks >= MAX_STOCKS) {
        printf("Error: Too many stocks.\n");
        return;
    }
    strcpy(stocks[numStocks].name, name);
    stocks[numStocks].price = price;
    numStocks++;
}

void addPriceHistory(double price) {
    if (numHistory >= MAX_HISTORY) {
        printf("Error: Too many price histories.\n");
        return;
    }
    time_t now = time(NULL);
    history[numHistory].date = now;
    history[numHistory].price = price;
    numHistory++;
}

void printStocks() {
    printf("Stocks:\n");
    for (int i = 0; i < numStocks; i++) {
        printf("%s $%.2f\n", stocks[i].name, stocks[i].price);
    }
}

void printPriceHistory() {
    printf("Price history:\n");
    for (int i = 0; i < numHistory; i++) {
        printf("%s $%.2f\n", ctime(&history[i].date), history[i].price);
    }
}

int main() {
    addStock("AAPL", 150.00);
    addStock("MSFT", 100.00);
    addPriceHistory(200.00);
    addPriceHistory(150.00);
    addPriceHistory(100.00);
    printStocks();
    printPriceHistory();
    return 0;
}