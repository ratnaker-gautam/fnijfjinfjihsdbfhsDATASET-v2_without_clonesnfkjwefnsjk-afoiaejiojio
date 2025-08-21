//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    float price;
    float change;
    float percentage_change;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} StockMarket;

void initializeStockMarket(StockMarket *market) {
    market->count = 0;
}

void addStock(StockMarket *market, const char *name, float price, float change) {
    if (market->count < MAX_STOCKS) {
        strncpy(market->stocks[market->count].name, name, NAME_LENGTH);
        market->stocks[market->count].price = price;
        market->stocks[market->count].change = change;
        market->stocks[market->count].percentage_change = (change / price) * 100;
        market->count++;
    } else {
        printf("Cannot add more stocks. Reached maximum limit of %d stocks.\n", MAX_STOCKS);
    }
}

void displayStocks(const StockMarket *market) {
    printf("\nStock Market Tracker\n");
    printf("-------------------------\n");
    printf("Name\t\tPrice\tChange\t%%Change\n");
    printf("-------------------------\n");
    for (int i = 0; i < market->count; i++) {
        printf("%-15s%.2f\t%.2f\t%.2f%%\n", market->stocks[i].name,
                market->stocks[i].price, market->stocks[i].change, market->stocks[i].percentage_change);
    }
    printf("\n");
}

void simulateStockMarket(StockMarket *market) {
    srand(time(NULL));
    for (int i = 0; i < market->count; i++) {
        float randomChange = ((rand() % 2000) - 1000) / 100.0; // Random change between -10.00 to 10.00
        market->stocks[i].price += randomChange;
        market->stocks[i].change = randomChange;
        market->stocks[i].percentage_change = (randomChange / market->stocks[i].price) * 100;
    }
}

int main() {
    StockMarket market;
    initializeStockMarket(&market);

    addStock(&market, "Apple", 145.30, 3.00);
    addStock(&market, "Tesla", 729.70, 5.00);
    addStock(&market, "Amazon", 3342.88, -10.00);
    addStock(&market, "Google", 2730.00, 12.50);
    addStock(&market, "Microsoft", 299.79, 1.25);

    displayStocks(&market);

    char command[10];
    while (1) {
        printf("Enter 'update' to simulate market changes, or 'exit' to quit: ");
        scanf("%s", command);

        if (strcmp(command, "update") == 0) {
            simulateStockMarket(&market);
            displayStocks(&market);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the market tracker. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}