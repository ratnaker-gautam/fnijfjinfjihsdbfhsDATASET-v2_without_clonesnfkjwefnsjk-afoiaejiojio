//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 10
#define SYMBOL_LEN 10
#define NAME_LEN 30

typedef struct {
    char symbol[SYMBOL_LEN];
    char name[NAME_LEN];
    float price;
    float change;
} Stock;

void displayStocks(Stock stocks[], int count) {
    printf("\nCurrent Stocks:\n");
    printf("-----------------------------------------------------\n");
    printf("%-10s %-30s %-10s %-10s\n", "Symbol", "Company Name", "Price", "Change");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10s %-30s $%-9.2f %+-9.2f%%\n", stocks[i].symbol, stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("-----------------------------------------------------\n");
}

void updateStockPrices(Stock stocks[], int count) {
    srand(time(0)); // Seed for randomness
    for (int i = 0; i < count; i++) {
        float changeAmount = ((rand() % 2000) - 1000) / 100.0; // Change in price from -10.00 to +10.00
        stocks[i].price += changeAmount;
        stocks[i].change = (changeAmount / (stocks[i].price - changeAmount)) * 100; // Percentage change
        if (stocks[i].price < 0) { // Ensure prices do not go negative
            stocks[i].price = 0;
        }
    }
}

void initializeStocks(Stock stocks[], int count) {
    const char *symbols[MAX_STOCKS] = {"AAPL", "GOOGL", "MSFT", "AMZN", "TSLA", "FB", "NFLX", "NVDA", "INTC", "CSCO"};
    const char *names[MAX_STOCKS] = {
        "Apple Inc.",
        "Alphabet Inc.",
        "Microsoft Corp.",
        "Amazon.com Inc.",
        "Tesla Inc.",
        "Meta Platforms Inc.",
        "Netflix Inc.",
        "NVIDIA Corp.",
        "Intel Corp.",
        "Cisco Systems Inc."
    };

    for (int i = 0; i < count; i++) {
        strcpy(stocks[i].symbol, symbols[i]);
        strcpy(stocks[i].name, names[i]);
        stocks[i].price = ((rand() % 20000) + 1000) / 100.0; // Initial price between 10.00 and 200.00
        stocks[i].change = 0.0;
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int stockCount = MAX_STOCKS;

    initializeStocks(stocks, stockCount);
    displayStocks(stocks, stockCount);

    char command[10];
    while (1) {
        printf("\nEnter 'update' to refresh stock prices or 'exit' to quit: ");
        scanf("%s", command);

        if (strcmp(command, "update") == 0) {
            updateStockPrices(stocks, stockCount);
            displayStocks(stocks, stockCount);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting stock market tracker. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}