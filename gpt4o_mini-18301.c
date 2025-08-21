//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define TICKER_SIZE 10
#define NAME_SIZE 50

typedef struct {
    char ticker[TICKER_SIZE];
    char name[NAME_SIZE];
    double current_price;
    double open_price;
    double high_price;
    double low_price;
    int volume;
    time_t last_updated;
} Stock;

void print_stock_info(Stock *stock) {
    printf("Ticker: %s\n", stock->ticker);
    printf("Name: %s\n", stock->name);
    printf("Current Price: $%.2f\n", stock->current_price);
    printf("Open Price: $%.2f\n", stock->open_price);
    printf("High Price: $%.2f\n", stock->high_price);
    printf("Low Price: $%.2f\n", stock->low_price);
    printf("Volume: %d shares\n", stock->volume);
    printf("Last Updated: %s", ctime(&(stock->last_updated)));
}

void update_stock_price(Stock *stock, double new_price, int new_volume) {
    stock->open_price = stock->current_price; // Set today's open price
    stock->current_price = new_price;
    if (new_price > stock->high_price || stock->high_price == 0) {
        stock->high_price = new_price;
    }
    if (new_price < stock->low_price || stock->low_price == 0) {
        stock->low_price = new_price;
    }
    stock->volume += new_volume; // Accumulate volume
    stock->last_updated = time(NULL); // Update last updated time
}

void display_all_stocks(Stock stocks[], int count) {
    printf("\n---- Stock Market Tracker ----\n");
    for (int i = 0; i < count; i++) {
        printf("\nStock %d:\n", i + 1);
        print_stock_info(&stocks[i]);
    }
    printf("\n-----------------------------\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    int stock_count = 0;

    // Adding sample stocks for tracking
    strcpy(stocks[0].ticker, "AAPL");
    strcpy(stocks[0].name, "Apple Inc.");
    stocks[0].current_price = 150.00;
    stocks[0].open_price = 148.00;
    stocks[0].high_price = 152.00;
    stocks[0].low_price = 147.00;
    stocks[0].volume = 1000000;
    stocks[0].last_updated = time(NULL);
    stock_count++;

    strcpy(stocks[1].ticker, "TSLA");
    strcpy(stocks[1].name, "Tesla Inc.");
    stocks[1].current_price = 880.00;
    stocks[1].open_price = 875.00;
    stocks[1].high_price = 895.00;
    stocks[1].low_price = 870.00;
    stocks[1].volume = 500000;
    stocks[1].last_updated = time(NULL);
    stock_count++;

    strcpy(stocks[2].ticker, "AMZN");
    strcpy(stocks[2].name, "Amazon.com Inc.");
    stocks[2].current_price = 3300.00;
    stocks[2].open_price = 3280.00;
    stocks[2].high_price = 3350.00;
    stocks[2].low_price = 3275.00;
    stocks[2].volume = 300000;
    stocks[2].last_updated = time(NULL);
    stock_count++;

    // Display initial stock information
    display_all_stocks(stocks, stock_count);

    // Simulate price updates
    update_stock_price(&stocks[0], 155.00, 150000);
    update_stock_price(&stocks[1], 890.00, 200000);
    update_stock_price(&stocks[2], 3400.00, 100000);

    // Display updated stock information
    display_all_stocks(stocks, stock_count);

    return 0;
}