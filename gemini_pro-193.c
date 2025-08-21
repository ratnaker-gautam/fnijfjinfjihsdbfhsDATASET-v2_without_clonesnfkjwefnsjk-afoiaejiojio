//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_STOCK_NAME_LENGTH 50

typedef struct {
    char name[MAX_STOCK_NAME_LENGTH];
    double price;
    double change;
    double percent_change;
} stock_t;

int main() {
    // Initialize the stock market
    stock_t stocks[MAX_STOCKS];
    int num_stocks = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Generate random stock data
    for (int i = 0; i < MAX_STOCKS; i++) {
        // Generate a random stock name
        char stock_name[MAX_STOCK_NAME_LENGTH];
        for (int j = 0; j < MAX_STOCK_NAME_LENGTH; j++) {
            stock_name[j] = 'A' + rand() % 26;
        }
        stock_name[MAX_STOCK_NAME_LENGTH - 1] = '\0';

        // Generate a random stock price
        double stock_price = (double)rand() / RAND_MAX * 100.0;

        // Generate a random stock change
        double stock_change = (double)rand() / RAND_MAX * 10.0 - 5.0;

        // Calculate the stock's percent change
        double stock_percent_change = stock_change / stock_price * 100.0;

        // Add the stock to the stock market
        strcpy(stocks[num_stocks].name, stock_name);
        stocks[num_stocks].price = stock_price;
        stocks[num_stocks].change = stock_change;
        stocks[num_stocks].percent_change = stock_percent_change;

        num_stocks++;
    }

    // Print the stock market data
    printf("Stock Market Data:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f (%.2f%%)\n", stocks[i].name, stocks[i].price, stocks[i].percent_change);
    }

    return 0;
}