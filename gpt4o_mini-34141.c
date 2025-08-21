//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char ticker[10];
    float price;
    int quantity;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} Portfolio;

void initializePortfolio(Portfolio *portfolio) {
    portfolio->count = 0;
}

void addStock(Portfolio *portfolio, const char *name, const char *ticker, float price, int quantity) {
    if (portfolio->count < MAX_STOCKS) {
        Stock newStock;
        strncpy(newStock.name, name, NAME_LENGTH);
        strncpy(newStock.ticker, ticker, 10);
        newStock.price = price;
        newStock.quantity = quantity;
        portfolio->stocks[portfolio->count++] = newStock;
    } else {
        printf("Portfolio is full! Cannot add more stocks.\n");
    }
}

void updateStockPrice(Portfolio *portfolio, const char *ticker, float newPrice) {
    for (int i = 0; i < portfolio->count; i++) {
        if (strcmp(portfolio->stocks[i].ticker, ticker) == 0) {
            portfolio->stocks[i].price = newPrice;
            printf("Updated price of %s (%s) to %.2f\n", portfolio->stocks[i].name, ticker, newPrice);
            return;
        }
    }
    printf("Stock with ticker %s not found!\n", ticker);
}

void displayPortfolio(const Portfolio *portfolio) {
    printf("\nYour Stock Portfolio:\n");
    printf("%-20s %-10s %-10s %-10s\n", "Stock Name", "Ticker", "Price", "Quantity");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < portfolio->count; i++) {
        printf("%-20s %-10s $%-9.2f %-10d\n", portfolio->stocks[i].name, portfolio->stocks[i].ticker, portfolio->stocks[i].price, portfolio->stocks[i].quantity);
    }
}

float calculateTotalValue(const Portfolio *portfolio) {
    float totalValue = 0.0;
    for (int i = 0; i < portfolio->count; i++) {
        totalValue += portfolio->stocks[i].price * portfolio->stocks[i].quantity;
    }
    return totalValue;
}

void simulateMarketChanges(Portfolio *portfolio) {
    srand(time(NULL));
    for (int i = 0; i < portfolio->count; i++) {
        float changeFactor = ((rand() % 200) - 100) / 1000.0; // Random change between -0.1 and 0.1
        portfolio->stocks[i].price += portfolio->stocks[i].price * changeFactor;
        if (portfolio->stocks[i].price < 0) {
            portfolio->stocks[i].price = 0; // Price can't be negative
        }
    }
}

int main() {
    Portfolio myPortfolio;
    initializePortfolio(&myPortfolio);

    addStock(&myPortfolio, "Apple Inc.", "AAPL", 150.25, 10);
    addStock(&myPortfolio, "Tesla Inc.", "TSLA", 700.50, 5);
    addStock(&myPortfolio, "Alphabet Inc.", "GOOGL", 2800.75, 2);

    displayPortfolio(&myPortfolio);

    printf("\nTotal Portfolio Value: $%.2f\n", calculateTotalValue(&myPortfolio));

    printf("\nSimulating market changes...\n");
    simulateMarketChanges(&myPortfolio);

    displayPortfolio(&myPortfolio);
    printf("\nTotal Portfolio Value after market changes: $%.2f\n", calculateTotalValue(&myPortfolio));

    printf("\nUpdating stock price...\n");
    updateStockPrice(&myPortfolio, "AAPL", 155.00);
    displayPortfolio(&myPortfolio);

    return 0;
}