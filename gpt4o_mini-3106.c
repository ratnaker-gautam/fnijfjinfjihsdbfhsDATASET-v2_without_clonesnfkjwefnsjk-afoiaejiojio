//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_STOCKS 100
#define TICKER_SIZE 10
#define NAME_SIZE 50

typedef struct {
    char ticker[TICKER_SIZE];
    char name[NAME_SIZE];
    float price;
    float change;
    int volume;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int stock_count;
} Portfolio;

void initialize_portfolio(Portfolio *portfolio) {
    portfolio->stock_count = 0;
}

bool add_stock(Portfolio *portfolio, const char *ticker, const char *name, float price, float change, int volume) {
    if (portfolio->stock_count >= MAX_STOCKS) {
        printf("Portfolio is full! Cannot add more stocks.\n");
        return false;
    }

    strcpy(portfolio->stocks[portfolio->stock_count].ticker, ticker);
    strcpy(portfolio->stocks[portfolio->stock_count].name, name);
    portfolio->stocks[portfolio->stock_count].price = price;
    portfolio->stocks[portfolio->stock_count].change = change;
    portfolio->stocks[portfolio->stock_count].volume = volume;
    
    portfolio->stock_count++;
    return true;
}

void display_stocks(const Portfolio *portfolio) {
    printf("\n--- Stock Portfolio ---\n");
    printf("%-10s | %-20s | %-10s | %-10s | %-10s\n", "Ticker", "Name", "Price", "Change", "Volume");
    printf("-------------------------------------------------------------\n");
    
    for (int i = 0; i < portfolio->stock_count; i++) {
        printf("%-10s | %-20s | %-10.2f | %-10.2f | %-10d\n", 
               portfolio->stocks[i].ticker,
               portfolio->stocks[i].name,
               portfolio->stocks[i].price,
               portfolio->stocks[i].change,
               portfolio->stocks[i].volume);
    }
}

void update_stock(Portfolio *portfolio, const char *ticker, float new_price, float new_change, int new_volume) {
    for (int i = 0; i < portfolio->stock_count; i++) {
        if (strcmp(portfolio->stocks[i].ticker, ticker) == 0) {
            portfolio->stocks[i].price = new_price;
            portfolio->stocks[i].change = new_change;
            portfolio->stocks[i].volume = new_volume;
            printf("Updated %s stock successfully!\n", ticker);
            return;
        }
    }
    printf("Stock with ticker %s not found in portfolio!\n", ticker);
}

void remove_stock(Portfolio *portfolio, const char *ticker) {
    for (int i = 0; i < portfolio->stock_count; i++) {
        if (strcmp(portfolio->stocks[i].ticker, ticker) == 0) {
            for (int j = i; j < portfolio->stock_count - 1; j++) {
                portfolio->stocks[j] = portfolio->stocks[j + 1];
            }
            portfolio->stock_count--;
            printf("Removed %s stock from portfolio successfully!\n", ticker);
            return;
        }
    }
    printf("Stock with ticker %s not found in portfolio!\n", ticker);
}

int main() {
    Portfolio my_portfolio;
    initialize_portfolio(&my_portfolio);
    
    add_stock(&my_portfolio, "AAPL", "Apple Inc.", 150.75, 1.25, 1000000);
    add_stock(&my_portfolio, "GOOGL", "Alphabet Inc.", 2800.50, -15.50, 500000);
    add_stock(&my_portfolio, "AMZN", "Amazon.com Inc.", 3300.00, 5.00, 300000);
    
    display_stocks(&my_portfolio); // Initial display

    update_stock(&my_portfolio, "AAPL", 155.00, 2.25, 1100000);
    remove_stock(&my_portfolio, "GOOGL");
    
    display_stocks(&my_portfolio); // Updated display

    // Sample exit behavior
    printf("\nExiting Stock Market Tracker. Goodbye!\n");
    return 0;
}