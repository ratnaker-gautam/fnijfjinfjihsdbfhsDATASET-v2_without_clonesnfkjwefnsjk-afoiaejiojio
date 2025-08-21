//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    float price;
    float change;
} Stock;

void displayStocks(Stock stocks[], int count) {
    printf("\n*** Stock Market Tracker ***\n");
    printf("Name                Price     Change\n");
    printf("-----------------------------------------\n");
    for(int i = 0; i < count; i++) {
        printf("%-20s $%.2f     %.2f%%\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("-----------------------------------------\n");
}

void updateStockPrices(Stock stocks[], int count) {
    for(int i = 0; i < count; i++) {
        float randomChange = ((float)(rand() % 200) - 100) / 100; // Random change -1 to +1
        stocks[i].change += randomChange;
        stocks[i].price += stocks[i].price * (randomChange / 100);
    }
}

void initializeStocks(Stock stocks[], int count) {
    const char* stockNames[MAX_STOCKS] = {"APPL", "GOOG", "TSLA", "AMZN", "MSFT", "FB", "NFLX", "NVDA", "INTC", "DIS"};
    for(int i = 0; i < count; i++) {
        strncpy(stocks[i].name, stockNames[i], NAME_LENGTH);
        stocks[i].price = (float)(rand() % 1000 + 1); // Random price from 1 to 1000
        stocks[i].change = 0; // Initial change
    }
}

void marketSimulation() {
    Stock stocks[MAX_STOCKS];
    int count = MAX_STOCKS;
    srand(time(NULL)); // Seed for random number generation

    initializeStocks(stocks, count);

    while(1) {
        displayStocks(stocks, count);
        updateStockPrices(stocks, count);
        
        printf("\nPress Enter to update stock prices or type 'exit' to quit...\n");
        char userInput[10];
        fgets(userInput, sizeof(userInput), stdin);

        if (strncmp(userInput, "exit", 4) == 0) {
            break;
        }
    }

    printf("\nThanks for using the Stock Market Tracker! Goodbye!\n");
}

int main() {
    marketSimulation();
    return 0;
}