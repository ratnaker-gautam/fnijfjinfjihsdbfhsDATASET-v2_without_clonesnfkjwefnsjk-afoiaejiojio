//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    int quantity;
} Stock;

void addStock(Stock stocks[], int numStocks, char* name, float price, int quantity) {
    if (numStocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[numStocks].name, name);
    stocks[numStocks].price = price;
    stocks[numStocks].quantity = quantity;

    numStocks++;
}

void displayStocks(Stock stocks[], int numStocks) {
    printf("Name\tPrice\tQuantity\n");

    for (int i = 0; i < numStocks; i++) {
        printf("%s\t%.2f\t%d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

void updateStockPrice(Stock stocks[], int numStocks, char* name, float newPrice) {
    for (int i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = newPrice;
            printf("Stock price for %s updated to %.2f\n", name, newPrice);
            break;
        }
    }
}

void updateStockQuantity(Stock stocks[], int numStocks, char* name, int newQuantity) {
    for (int i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].quantity = newQuantity;
            printf("Stock quantity for %s updated to %d\n", name, newQuantity);
            break;
        }
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    addStock(stocks, numStocks, "Apple", 150.50, 1000);
    addStock(stocks, numStocks, "Google", 1200.75, 500);
    addStock(stocks, numStocks, "Microsoft", 260.90, 750);

    displayStocks(stocks, numStocks);

    updateStockPrice(stocks, numStocks, "Apple", 152.25);
    updateStockQuantity(stocks, numStocks, "Google", 550);

    displayStocks(stocks, numStocks);

    return 0;
}