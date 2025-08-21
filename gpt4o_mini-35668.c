//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_COMPANIES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int volume;
} Stock;

void printStock(Stock stock) {
    printf("Company: %s\n", stock.name);
    printf("Current Price: %.2f\n", stock.price);
    printf("Volume: %d\n", stock.volume);
    printf("----------------------------------\n");
}

void updateStock(Stock *stock) {
    // Randomly adjust the stock price and volume
    float change = ((float)rand() / RAND_MAX) * 5.0f - 2.5f; // Random change between -2.5 and 2.5
    stock->price += change;
    if (stock->price < 0) stock->price = 0; // Price can't be negative
    stock->volume = rand() % 1000 + 1; // random volume between 1 and 1000
}

void displayAllStocks(Stock stocks[], int count) {
    printf("Stock Market Tracker\n");
    printf("====================\n");
    for (int i = 0; i < count; i++) {
        printStock(stocks[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Stock stocks[MAX_COMPANIES];
    int companyCount = 0;

    // Initialize some example stocks
    strcpy(stocks[companyCount].name, "Acme Corp");
    stocks[companyCount].price = 100.00;
    stocks[companyCount].volume = 500;
    companyCount++;

    strcpy(stocks[companyCount].name, "Globex Corp");
    stocks[companyCount].price = 150.50;
    stocks[companyCount].volume = 300;
    companyCount++;

    strcpy(stocks[companyCount].name, "Initech");
    stocks[companyCount].price = 75.25;
    stocks[companyCount].volume = 700;
    companyCount++;

    strcpy(stocks[companyCount].name, "Hooli");
    stocks[companyCount].price = 120.00;
    stocks[companyCount].volume = 200;
    companyCount++;

    strcpy(stocks[companyCount].name, "Umbrella Corp");
    stocks[companyCount].price = 200.00;
    stocks[companyCount].volume = 80;
    companyCount++;

    // Run the stock tracker
    while (1) {
        displayAllStocks(stocks, companyCount);
        sleep(5); // Sleep for 5 seconds to simulate passing time
        printf("Updating stock prices...\n");
        
        for (int i = 0; i < companyCount; i++) {
            updateStock(&stocks[i]);
        }
    }

    return 0;
}