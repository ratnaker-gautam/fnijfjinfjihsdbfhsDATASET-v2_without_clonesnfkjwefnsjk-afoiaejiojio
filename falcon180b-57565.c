//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_TIME 100
#define MAX_NAME 100

// Define the structure of a stock
typedef struct {
    char name[MAX_NAME];
    float price;
    int time;
} Stock;

// Function to initialize the stock market with random stocks
void initStockMarket(Stock stocks[]) {
    int i;
    for (i = 0; i < MAX_STOCKS; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].price = rand() % 1000;
        stocks[i].time = rand() % MAX_TIME;
    }
}

// Function to print the current state of the stock market
void printStockMarket(Stock stocks[]) {
    int i;
    for (i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].name[0]!= '\0') {
            printf("%s: $%.2f (%d minutes ago)\n", stocks[i].name, stocks[i].price, stocks[i].time / 60);
        }
    }
}

// Function to simulate the stock market for a given number of minutes
void simulateStockMarket(Stock stocks[], int minutes) {
    int i;
    for (i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].name[0]!= '\0') {
            stocks[i].price += rand() % 50 - 25;
            stocks[i].time++;
        }
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int i;

    // Initialize the stock market with random stocks
    initStockMarket(stocks);

    // Print the initial state of the stock market
    printf("Initial state of the stock market:\n");
    printStockMarket(stocks);

    // Simulate the stock market for 10 minutes
    simulateStockMarket(stocks, 10);

    // Print the final state of the stock market
    printf("\nFinal state of the stock market:\n");
    printStockMarket(stocks);

    return 0;
}