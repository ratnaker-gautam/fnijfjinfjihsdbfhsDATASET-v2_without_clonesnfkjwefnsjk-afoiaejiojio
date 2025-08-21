//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: careful
// Stock Market Tracker Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for stock data
struct Stock {
    char name[100];
    float price;
    int quantity;
};

// Define structure for stock portfolio
struct Portfolio {
    struct Stock stocks[10];
    int num_stocks;
};

// Define function to add stock to portfolio
void addStock(struct Portfolio *portfolio, struct Stock stock) {
    portfolio->stocks[portfolio->num_stocks] = stock;
    portfolio->num_stocks++;
}

// Define function to remove stock from portfolio
void removeStock(struct Portfolio *portfolio, char *name) {
    for (int i = 0; i < portfolio->num_stocks; i++) {
        if (strcmp(portfolio->stocks[i].name, name) == 0) {
            for (int j = i; j < portfolio->num_stocks - 1; j++) {
                portfolio->stocks[j] = portfolio->stocks[j + 1];
            }
            portfolio->num_stocks--;
            break;
        }
    }
}

// Define function to update stock price
void updateStockPrice(struct Portfolio *portfolio, char *name, float price) {
    for (int i = 0; i < portfolio->num_stocks; i++) {
        if (strcmp(portfolio->stocks[i].name, name) == 0) {
            portfolio->stocks[i].price = price;
            break;
        }
    }
}

// Define function to calculate portfolio value
float calculatePortfolioValue(struct Portfolio *portfolio) {
    float total = 0;
    for (int i = 0; i < portfolio->num_stocks; i++) {
        total += portfolio->stocks[i].price * portfolio->stocks[i].quantity;
    }
    return total;
}

int main() {
    // Initialize portfolio
    struct Portfolio portfolio = {0};

    // Add stocks to portfolio
    struct Stock stock1 = {"Apple", 100.0, 10};
    struct Stock stock2 = {"Microsoft", 50.0, 20};
    struct Stock stock3 = {"Amazon", 150.0, 30};
    addStock(&portfolio, stock1);
    addStock(&portfolio, stock2);
    addStock(&portfolio, stock3);

    // Remove stock from portfolio
    removeStock(&portfolio, "Microsoft");

    // Update stock price
    updateStockPrice(&portfolio, "Apple", 120.0);

    // Calculate portfolio value
    float portfolioValue = calculatePortfolioValue(&portfolio);
    printf("Portfolio value: %f\n", portfolioValue);

    return 0;
}