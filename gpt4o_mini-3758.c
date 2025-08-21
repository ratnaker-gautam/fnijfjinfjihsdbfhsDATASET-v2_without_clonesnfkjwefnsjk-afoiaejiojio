//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float price;
    int quantity;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int stock_count;
} StockPortfolio;

void initializePortfolio(StockPortfolio *portfolio) {
    portfolio->stock_count = 0;
}

void addStock(StockPortfolio *portfolio, const char *name, float price, int quantity) {
    if (portfolio->stock_count < MAX_STOCKS) {
        strcpy(portfolio->stocks[portfolio->stock_count].name, name);
        portfolio->stocks[portfolio->stock_count].price = price;
        portfolio->stocks[portfolio->stock_count].quantity = quantity;
        portfolio->stock_count++;
    } else {
        printf("Portfolio is full! Unable to add more stocks.\n");
    }
}

void updateStockPrice(StockPortfolio *portfolio, const char *name, float new_price) {
    for (int i = 0; i < portfolio->stock_count; i++) {
        if (strcmp(portfolio->stocks[i].name, name) == 0) {
            portfolio->stocks[i].price = new_price;
            printf("Updated %s price to %.2f\n", name, new_price);
            return;
        }
    }
    printf("Stock %s not found in portfolio.\n", name);
}

void displayPortfolio(StockPortfolio *portfolio) {
    printf("Your Stock Portfolio:\n");
    for (int i = 0; i < portfolio->stock_count; i++) {
        Stock *stock = &portfolio->stocks[i];
        float total_value = stock->price * stock->quantity;
        printf("%s: %.2f (%d shares) - Total Value: %.2f\n", stock->name, stock->price, stock->quantity, total_value);
    }
}

float calculateTotalValue(StockPortfolio *portfolio) {
    float total_value = 0.0;
    for (int i = 0; i < portfolio->stock_count; i++) {
        total_value += portfolio->stocks[i].price * portfolio->stocks[i].quantity;
    }
    return total_value;
}

int main() {
    StockPortfolio portfolio;
    initializePortfolio(&portfolio);
    
    addStock(&portfolio, "AAPL", 145.32, 10);
    addStock(&portfolio, "MSFT", 299.76, 8);
    addStock(&portfolio, "GOOGL", 2752.88, 5);
    
    displayPortfolio(&portfolio);
    
    updateStockPrice(&portfolio, "AAPL", 150.00);
    
    printf("Total Portfolio Value: %.2f\n", calculateTotalValue(&portfolio));

    // Demonstrate adding more stocks
    addStock(&portfolio, "AMZN", 3440.00, 2);
    displayPortfolio(&portfolio);
    
    updateStockPrice(&portfolio, "TSLA", 730.00);  // Stock not found
    
    return 0;
}