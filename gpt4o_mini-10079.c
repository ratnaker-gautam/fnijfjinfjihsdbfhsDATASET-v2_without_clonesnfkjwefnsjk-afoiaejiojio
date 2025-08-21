//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define NAME_LENGTH 50
#define SYMBOL_LENGTH 10

typedef struct {
    char name[NAME_LENGTH];
    char symbol[SYMBOL_LENGTH];
    float current_price;
    float price_change;
    int volume;
} Stock;

void initialize_stock(Stock *stock, const char *name, const char *symbol, float price, float change, int volume) {
    strncpy(stock->name, name, NAME_LENGTH);
    strncpy(stock->symbol, symbol, SYMBOL_LENGTH);
    stock->current_price = price;
    stock->price_change = change;
    stock->volume = volume;
}

void display_stock(const Stock *stock) {
    printf("Stock Name: %s\n", stock->name);
    printf("Symbol: %s\n", stock->symbol);
    printf("Current Price: $%.2f\n", stock->current_price);
    printf("Price Change: $%.2f\n", stock->price_change);
    printf("Volume: %d\n\n", stock->volume);
}

void get_current_time() {
    time_t rawtime;
    struct tm *timeinfo;
    char buffer[80];

    time(&rawtime);
    timeinfo = localtime(&rawtime);
    
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    printf("Current Date and Time: %s\n", buffer);
}

void update_stock_price(Stock *stock) {
    // Simulating price change
    float change = ((float)(rand() % 200 - 100)) / 100; // Range: -1 to 1
    stock->current_price += change;
    stock->price_change = change;
    stock->volume += rand() % 100; // Simulate volume change
}

void display_stock_market(const Stock stocks[], int count) {
    printf("=== Stock Market Tracker ===\n");
    get_current_time();
    printf("===========================\n");
    for(int i = 0; i < count; i++) {
        display_stock(&stocks[i]);
    }
    printf("===========================\n");
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    Stock stocks[MAX_STOCKS];
    int stock_count = 0;

    // Initialize some stocks
    initialize_stock(&stocks[stock_count++], "Apple Inc.", "AAPL", 150.55, 0.00, 100000);
    initialize_stock(&stocks[stock_count++], "Google LLC", "GOOGL", 2800.00, 0.00, 120000);
    initialize_stock(&stocks[stock_count++], "Amazon.com Inc.", "AMZN", 3300.25, 0.00, 80000);
    initialize_stock(&stocks[stock_count++], "Tesla Inc.", "TSLA", 675.50, 0.00, 50000);
    initialize_stock(&stocks[stock_count++], "Microsoft Corporation", "MSFT", 299.35, 0.00, 60000);

    // Main loop to update and display stock info
    for (int i = 0; i < 10; i++) {
        // Update prices for the stocks
        for (int j = 0; j < stock_count; j++) {
            update_stock_price(&stocks[j]);
        }
        
        // Display updated stock information
        display_stock_market(stocks, stock_count);

        // Sleep for 2 seconds (simulating time passing for the next update)
        sleep(2);
    }

    return 0;
}