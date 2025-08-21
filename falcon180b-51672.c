//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_STOCKS 10
#define NUM_DAYS 30

typedef struct {
    char name[20];
    double price;
} Stock;

void generateRandomPrices(Stock stocks[NUM_STOCKS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_STOCKS; i++) {
        stocks[i].price = rand() % 1000;
    }
}

void printStockPrices(Stock stocks[NUM_STOCKS]) {
    printf("Stock Prices:\n");
    for (int i = 0; i < NUM_STOCKS; i++) {
        printf("%s: $%.2f\n", stocks[i].name, stocks[i].price);
    }
}

void simulateStockMarket(Stock stocks[NUM_STOCKS], int days) {
    double change;
    for (int i = 0; i < days; i++) {
        for (int j = 0; j < NUM_STOCKS; j++) {
            change = rand() % 50 - 25;
            stocks[j].price += change;
            if (stocks[j].price < 0) {
                stocks[j].price = 0;
            }
        }
        printf("Day %d:\n", i+1);
        printStockPrices(stocks);
        printf("\n");
    }
}

int main() {
    Stock stocks[NUM_STOCKS];
    generateRandomPrices(stocks);
    printf("Initial Stock Prices:\n");
    printStockPrices(stocks);
    printf("\nSimulating stock market for %d days...\n", NUM_DAYS);
    simulateStockMarket(stocks, NUM_DAYS);
    return 0;
}