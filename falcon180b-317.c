//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100

typedef struct {
    char name[20];
    float price;
    int quantity;
} Stock;

void addStock(Stock* stocks, int numStocks, char* name, float price, int quantity) {
    int i;
    for(i=0; i<numStocks; i++) {
        if(strcmp(stocks[i].name, name) == 0) {
            printf("Stock already exists.\n");
            return;
        }
    }
    strcpy(stocks[numStocks].name, name);
    stocks[numStocks].price = price;
    stocks[numStocks].quantity = quantity;
    numStocks++;
}

void updateStock(Stock* stocks, int numStocks, char* name, float price, int quantity) {
    int i;
    for(i=0; i<numStocks; i++) {
        if(strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = price;
            stocks[i].quantity = quantity;
            return;
        }
    }
    printf("Stock not found.\n");
}

void deleteStock(Stock* stocks, int numStocks, char* name) {
    int i;
    for(i=0; i<numStocks; i++) {
        if(strcmp(stocks[i].name, name) == 0) {
            memmove(&stocks[i], &stocks[i+1], (numStocks-i-1)*sizeof(Stock));
            numStocks--;
            return;
        }
    }
    printf("Stock not found.\n");
}

void displayStocks(Stock* stocks, int numStocks) {
    int i;
    for(i=0; i<numStocks; i++) {
        printf("%s - $%.2f - %d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    addStock(stocks, numStocks, "AAPL", 150.00, 100);
    addStock(stocks, numStocks, "MSFT", 200.00, 50);
    addStock(stocks, numStocks, "GOOG", 1200.00, 25);

    displayStocks(stocks, numStocks);

    updateStock(stocks, numStocks, "AAPL", 160.00, 75);

    displayStocks(stocks, numStocks);

    deleteStock(stocks, numStocks, "MSFT");

    displayStocks(stocks, numStocks);

    return 0;
}