//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    float change;
} Stock;

void initializeStocks(Stock stocks[], int n) {
    const char* stockNames[] = {
        "AAPL", "GOOGL", "AMZN", "MSFT", "TSLA", "FB", "NFLX", "BRK.A", "NVDA", "V"
    };
    
    for (int i = 0; i < n; i++) {
        strncpy(stocks[i].name, stockNames[i % 10], MAX_NAME_LEN);
        stocks[i].price = 100.0 + (rand() % 10000) / 100.0;  // Random price between 100 and 200
        stocks[i].change = ((rand() % 2000) - 1000) / 10.0;     // Random change between -100.0 and 100.0
    }
}

void displayStockPrices(Stock stocks[], int n) {
    printf("\n--- Stock Market Tracker ---\n");
    printf("%-10s %-10s %-10s\n", "Name", "Price", "Change");
    printf("----------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-10s $%-9.2f %+6.2f\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("----------------------------------\n");
}

void updateStockPrices(Stock stocks[], int n) {
    for (int i = 0; i < n; i++) {
        float fluctuation = ((rand() % 2000) - 1000) / 100.0; // Fluctuation between -10.0 and 10.0
        stocks[i].price += fluctuation;
        stocks[i].change = fluctuation;  // Update change to reflect this new fluctuation
    }
}

void displayWelcomeMessage() {
    printf("Welcome to the mind-bending Stock Market Tracker!\n");
    printf("Brace yourself as we dive into the chaotic world of stocks!\n");
    printf("-----------------------------------------------\n");
}

void pauseExecution(int milliseconds) {
    clock_t start_time = clock();
    while (clock() < start_time + milliseconds);
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    Stock stocks[MAX_STOCKS];
    int numberOfStocks = 10;

    displayWelcomeMessage();
    
    initializeStocks(stocks, numberOfStocks);
    displayStockPrices(stocks, numberOfStocks);
    
    char command[10];
    
    while (1) {
        printf("\nType 'update' to refresh prices or 'exit' to quit: ");
        scanf("%s", command);

        if (strcmp(command, "update") == 0) {
            updateStockPrices(stocks, numberOfStocks);
            displayStockPrices(stocks, numberOfStocks);
            pauseExecution(1000);
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for using the Stock Market Tracker!\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}