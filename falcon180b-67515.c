//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define MAX_STOCKS 100
#define MAX_HISTORY 365

typedef struct {
    char name[50];
    double price;
    time_t date;
} Stock;

Stock stocks[MAX_STOCKS];
int numStocks;

void addStock(char *name) {
    if (numStocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    strcpy(stocks[numStocks].name, name);
    stocks[numStocks].price = 0.0;
    stocks[numStocks].date = 0;
    numStocks++;
}

void removeStock(int index) {
    if (index < 0 || index >= numStocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }
    numStocks--;
    for (int i = index; i < numStocks; i++) {
        strcpy(stocks[i].name, stocks[i+1].name);
        stocks[i].price = stocks[i+1].price;
        stocks[i].date = stocks[i+1].date;
    }
}

void updateStockPrice(int index, double newPrice) {
    if (index < 0 || index >= numStocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }
    stocks[index].price = newPrice;
    stocks[index].date = time(NULL);
}

void printStockHistory(int index, int numDays) {
    if (index < 0 || index >= numStocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }
    if (numDays <= 0) {
        printf("Error: Invalid number of days.\n");
        return;
    }
    int startIndex = (index - 1 + numStocks) % numStocks;
    int endIndex = (index - 1 + numStocks) % numStocks;
    for (int i = startIndex; i <= endIndex; i++) {
        if (i >= numStocks) {
            break;
        }
        printf("%s %.2f %s\n", stocks[i].name, stocks[i].price, ctime(&stocks[i].date));
    }
}

int main() {
    addStock("AAPL");
    addStock("GOOG");
    addStock("MSFT");
    updateStockPrice(0, 500.00);
    printStockHistory(0, 30);
    removeStock(2);
    printStockHistory(0, 30);
    return 0;
}