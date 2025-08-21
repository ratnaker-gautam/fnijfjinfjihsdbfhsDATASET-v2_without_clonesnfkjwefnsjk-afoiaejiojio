//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_DAYS 30

// Structure to hold stock information
typedef struct {
    char name[20];
    float price;
} Stock;

// Function to initialize a stock with random data
void initStock(Stock* s) {
    srand(time(NULL));
    strcpy(s->name, "Stock ");
    s->price = rand() % 100;
}

// Function to print a stock
void printStock(Stock s) {
    printf("%s: $%.2f\n", s.name, s.price);
}

// Function to simulate a day of trading and update stock prices
void simulateDay(Stock* stocks, int numStocks) {
    for (int i = 0; i < numStocks; i++) {
        stocks[i].price += rand() % 10 - 5; // Randomly increase or decrease price by up to $5
    }
}

// Function to display a table of stocks with headers
void displayStocks(Stock* stocks, int numStocks) {
    printf("+----+----------------+----------------+\n");
    printf("| #  | Name            | Price           |\n");
    printf("+----+----------------+----------------+\n");
    for (int i = 0; i < numStocks; i++) {
        printStock(stocks[i]);
    }
    printf("+----+----------------+----------------+\n");
}

int main() {
    // Initialize an array of stocks
    Stock stocks[MAX_STOCKS];

    // Initialize each stock with random data
    for (int i = 0; i < MAX_STOCKS; i++) {
        initStock(&stocks[i]);
    }

    // Simulate trading for a month
    for (int day = 1; day <= MAX_DAYS; day++) {
        simulateDay(stocks, MAX_STOCKS);

        // Display the current state of the stocks
        printf("Day %d:\n", day);
        displayStocks(stocks, MAX_STOCKS);
        printf("\n");
    }

    return 0;
}