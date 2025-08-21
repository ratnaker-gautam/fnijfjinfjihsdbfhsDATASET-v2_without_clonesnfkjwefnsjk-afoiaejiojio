//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Structure to hold stock information
typedef struct {
    char name[30];
    char symbol[10];
    float price;
    int change; // in cents
} Stock;

// Function prototypes
void printStock(const Stock *stock);
void updatePrice(Stock *stock);
void displayStocks(const Stock *stocks, int numStocks);
void simulateMarket(Stock *stocks, int numStocks);

int main() {
    int numStocks = 5;
    Stock stocks[] = {
        {"Tech Innovations", "TINC", 150.75, 25},
        {"Green Energy", "GENR", 80.50, -15},
        {"Health Solutions", "HSOL", 95.30, 12},
        {"Auto Drives", "ADRV", 120.95, 0},
        {"Foodie Delights", "FDLT", 45.20, 5},
    };

    printf("Welcome to the Visionary Stock Market Tracker!\n");
    printf("===============================================\n");

    while (1) {
        displayStocks(stocks, numStocks);
        printf("Press Enter to simulate market fluctuations...");
        getchar(); // wait for user input
        simulateMarket(stocks, numStocks);
        printf("\n");
        sleep(2); // pause before refreshing
    }

    return 0;
}

// Function to display all stocks
void displayStocks(const Stock *stocks, int numStocks) {
    printf("\nCurrent Stock Prices:\n");
    printf("----------------------------------------------------\n");
    printf("%-25s %-10s %-10s %-10s\n", "Stock Name", "Symbol", "Price", "Change");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < numStocks; i++) {
        printStock(&stocks[i]);
    }
    printf("----------------------------------------------------\n");
}

// Function to print a single stock's information
void printStock(const Stock *stock) {
    printf("%-25s %-10s $%-9.2f %d.%02d\n", 
           stock->name, 
           stock->symbol, 
           stock->price, 
           stock->change / 100, 
           abs(stock->change % 100));
}

// Function to generate a random price change
void updatePrice(Stock *stock) {
    int fluctuation = (rand() % 61) - 30; // random change between -30 to +30 cents
    stock->price += (float)fluctuation / 100.0;
    stock->change += fluctuation;
}

// Function to simulate market price changes
void simulateMarket(Stock *stocks, int numStocks) {
    srand(time(NULL)); // Seed random number generator
    for (int i = 0; i < numStocks; i++) {
        updatePrice(&stocks[i]);
    }
}