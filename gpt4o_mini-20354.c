//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100

typedef struct {
    char name[50];
    char symbol[10];
    float current_price;
    float previous_price;
} Stock;

Stock stocks[MAX_STOCKS];
int stock_count = 0;

void add_stock(const char *name, const char *symbol, float current_price) {
    if (stock_count >= MAX_STOCKS) {
        printf("Unable to add stock. Maximum stock limit reached.\n");
        return;
    }
    
    strncpy(stocks[stock_count].name, name, sizeof(stocks[stock_count].name) - 1);
    strncpy(stocks[stock_count].symbol, symbol, sizeof(stocks[stock_count].symbol) - 1);
    stocks[stock_count].current_price = current_price;
    stocks[stock_count].previous_price = current_price; // initial previous price
    stock_count++;
}

void update_stock_price(const char *symbol, float new_price) {
    for (int i = 0; i < stock_count; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].previous_price = stocks[i].current_price; // set previous price before updating
            stocks[i].current_price = new_price;
            return;
        }
    }
    printf("Stock with symbol %s not found.\n", symbol);
}

float get_price_change_percentage(float old_price, float new_price) {
    if (old_price == 0) return 0; // prevent division by zero
    return ((new_price - old_price) / old_price) * 100;
}

void display_stocks() {
    printf("\nCurrent Stock Prices:\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < stock_count; i++) {
        float change_percentage = get_price_change_percentage(stocks[i].previous_price, stocks[i].current_price);
        printf("Name: %-20s | Symbol: %-6s | Current Price: $%-8.2f | Change: %+6.2f%%\n",
            stocks[i].name, stocks[i].symbol, stocks[i].current_price, change_percentage);
    }
    printf("-------------------------------------------------\n");
}

int main() {
    add_stock("Apple Inc.", "AAPL", 150.00);
    add_stock("Tesla Inc.", "TSLA", 720.00);
    add_stock("Amazon.com Inc.", "AMZN", 3300.00);
    add_stock("Google LLC", "GOOGL", 2800.00);
    add_stock("Microsoft Corp.", "MSFT", 290.00);

    // Display initial stock prices
    display_stocks();

    // Simulate stock price updates
    update_stock_price("AAPL", 155.00);
    update_stock_price("TSLA", 710.00);
    update_stock_price("AMZN", 3350.00);
    update_stock_price("GOOGL", 2750.00);
    update_stock_price("MSFT", 295.00);

    // Display updated stock prices
    display_stocks();

    // Simulate some more stock price changes
    update_stock_price("AAPL", 160.00);
    update_stock_price("TSLA", 700.00);
    update_stock_price("AMZN", 3400.00);

    // Final stock prices display
    display_stocks();

    return 0;
}