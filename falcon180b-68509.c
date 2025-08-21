//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_STOCKS 100
#define MAX_DAYS 365

// Define a structure for each stock
typedef struct {
    char name[20];
    double price[MAX_DAYS];
} Stock;

// Function to initialize a stock with the given name and price
void initStock(Stock* s, char* name, double price) {
    strcpy(s->name, name);
    for (int i = 0; i < MAX_DAYS; i++) {
        s->price[i] = price;
    }
}

// Function to print a stock's name and price on a given day
void printStock(Stock* s, int day) {
    printf("Stock: %s\n", s->name);
    printf("Price on day %d: %.2f\n", day, s->price[day]);
}

// Function to update a stock's price on a given day
void updateStock(Stock* s, int day, double price) {
    s->price[day] = price;
}

// Function to simulate the stock market for a given number of days
void simulateStockMarket(Stock* stocks, int numStocks, int numDays) {
    for (int i = 0; i < numStocks; i++) {
        printf("Initializing stock %d: %s\n", i+1, stocks[i].name);
    }
    for (int day = 0; day < numDays; day++) {
        for (int i = 0; i < numStocks; i++) {
            printf("Updating stock %d on day %d\n", i+1, day+1);
            updateStock(&stocks[i], day, stocks[i].price[day] * (1 + rand() % 11) / 100.0);
        }
    }
    for (int i = 0; i < numStocks; i++) {
        printf("Printing final price of stock %d\n", i+1);
        printStock(&stocks[i], numDays-1);
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    // Initialize stocks
    initStock(&stocks[numStocks], "AAPL", 100.0);
    numStocks++;
    initStock(&stocks[numStocks], "GOOG", 200.0);
    numStocks++;
    initStock(&stocks[numStocks], "MSFT", 300.0);
    numStocks++;

    // Simulate stock market for 365 days
    simulateStockMarket(stocks, numStocks, MAX_DAYS);

    return 0;
}