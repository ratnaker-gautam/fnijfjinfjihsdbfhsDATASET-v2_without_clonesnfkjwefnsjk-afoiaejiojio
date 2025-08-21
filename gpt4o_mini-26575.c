//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100

typedef struct {
    char symbol[10];
    float price;
} Stock;

void generate_random_stock_data(Stock* stocks, int count) {
    const char* symbols[] = {"AAPL", "GOOGL", "AMZN", "MSFT", "TSLA", "FB", "NFLX", "DIS", "NVDA", "INTC"};
    for (int i = 0; i < count; i++) {
        strcpy(stocks[i].symbol, symbols[rand() % 10]);
        stocks[i].price = (float)(rand() % 10000) / 100 + (float)(rand() % 100) / 100; // Random price between 0.00 to 100.00
    }
}

void print_stock_data(Stock* stocks, int count) {
    printf("\nStock Market Data:\n");
    printf("-----------------------------------\n");
    printf("| %-8s |   Price   |\n", "Symbol");
    printf("-----------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-8s | $%-8.2f |\n", stocks[i].symbol, stocks[i].price);
    }
    printf("-----------------------------------\n");
}

void update_stock_prices(Stock* stocks, int count) {
    for (int i = 0; i < count; i++) {
        // Simulate price change
        float change = ((rand() % 401) - 200) / 100.0; // Change between -2.00 and 2.00
        stocks[i].price += change;
        if (stocks[i].price < 0) {
            stocks[i].price = 0; // Ensure prices don't go negative
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Stock stocks[MAX_STOCKS];
    int stock_count = 10; // Example with 10 stock symbols

    // Generate initial stock data
    generate_random_stock_data(stocks, stock_count);
    
    printf("Welcome to the Stock Market Tracker!\n");
    printf("Press Enter anytime to refresh stock prices...");
    
    // Print initial stock data
    print_stock_data(stocks, stock_count);

    char c; // Variable to capture user input
    while (1) {
        // Wait for a key press (doesn't really wait; just simulating refresh on Enter)
        c = getchar();
        if (c == '\n') { // On Enter key
            printf("\nRefreshing stock prices...\n");
            update_stock_prices(stocks, stock_count);
            print_stock_data(stocks, stock_count);
        }
    }

    return 0;
}