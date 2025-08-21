//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int shares;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} StockPortfolio;

void initializePortfolio(StockPortfolio *portfolio) {
    portfolio->count = 0;
}

void addStock(StockPortfolio *portfolio, const char *name, float price, int shares) {
    if (portfolio->count >= MAX_STOCKS) {
        printf("Cannot add more stocks. Portfolio full!\n");
        return;
    }
    strncpy(portfolio->stocks[portfolio->count].name, name, MAX_NAME_LENGTH);
    portfolio->stocks[portfolio->count].price = price;
    portfolio->stocks[portfolio->count].shares = shares;
    portfolio->count++;
}

void updateStock(StockPortfolio *portfolio, const char *name, float newPrice) {
    for (int i = 0; i < portfolio->count; i++) {
        if (strcmp(portfolio->stocks[i].name, name) == 0) {
            portfolio->stocks[i].price = newPrice;
            printf("Updated %s to new price: %.2f\n", name, newPrice);
            return;
        }
    }
    printf("Stock %s not found in portfolio.\n", name);
}

void displayPortfolio(const StockPortfolio *portfolio) {
    printf("\n*** Stock Portfolio ***\n");
    printf("%-25s%-10s%-10s\n", "Stock Name", "Price", "Shares");
    printf("-----------------------------------------\n");
    
    for (int i = 0; i < portfolio->count; i++) {
        printf("%-25s%-10.2f%-10d\n", 
               portfolio->stocks[i].name, 
               portfolio->stocks[i].price, 
               portfolio->stocks[i].shares);
    }
    printf("-----------------------------------------\n");
}

float calculateTotalValue(const StockPortfolio *portfolio) {
    float totalValue = 0.0f;
    for (int i = 0; i < portfolio->count; i++) {
        totalValue += portfolio->stocks[i].price * portfolio->stocks[i].shares;
    }
    return totalValue;
}

int main() {
    StockPortfolio myPortfolio;
    initializePortfolio(&myPortfolio);

    addStock(&myPortfolio, "AAPL", 150.50, 10);
    addStock(&myPortfolio, "GOOGL", 2800.15, 5);
    addStock(&myPortfolio, "AMZN", 3300.25, 2);
    
    displayPortfolio(&myPortfolio);
    
    float totalValue = calculateTotalValue(&myPortfolio);
    printf("Total Portfolio Value: %.2f\n", totalValue);
    
    updateStock(&myPortfolio, "AAPL", 155.75);
    updateStock(&myPortfolio, "TSLA", 700.00);  // Not found

    displayPortfolio(&myPortfolio);
    
    return 0;
}