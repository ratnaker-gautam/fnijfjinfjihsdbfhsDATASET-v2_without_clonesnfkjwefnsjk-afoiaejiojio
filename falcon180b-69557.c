//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

// define the number of stocks to track
#define NUM_STOCKS 5

// define the maximum number of characters for a stock symbol
#define MAX_SYMBOL_LENGTH 10

// define the maximum number of characters for a stock name
#define MAX_NAME_LENGTH 50

// define the structure for a stock
typedef struct {
    char symbol[MAX_SYMBOL_LENGTH];
    char name[MAX_NAME_LENGTH];
    double price;
    int shares;
} Stock;

// define the main function
int main() {

    // create an array of stocks
    Stock stocks[NUM_STOCKS] = {{"AAPL", "Apple Inc.", 150.00, 100},
                                 {"GOOG", "Alphabet Inc.", 1100.00, 50},
                                 {"MSFT", "Microsoft Corporation", 260.00, 75},
                                 {"AMZN", "Amazon.com Inc.", 3400.00, 25},
                                 {"TSLA", "Tesla Inc.", 800.00, 30}};

    // print the initial portfolio value
    double portfolio_value = 0.0;
    for (int i = 0; i < NUM_STOCKS; i++) {
        portfolio_value += stocks[i].price * stocks[i].shares;
    }
    printf("Initial portfolio value: $%.2f\n", portfolio_value);

    // simulate the stock market
    for (int day = 0; day < 30; day++) {

        // update the stock prices
        for (int i = 0; i < NUM_STOCKS; i++) {
            stocks[i].price += (rand() % 101 - 50) / 100.0;
        }

        // print the daily portfolio value
        portfolio_value = 0.0;
        for (int i = 0; i < NUM_STOCKS; i++) {
            portfolio_value += stocks[i].price * stocks[i].shares;
        }
        printf("Day %d portfolio value: $%.2f\n", day + 1, portfolio_value);
    }

    return 0;
}