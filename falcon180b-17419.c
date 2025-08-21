//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_DECIMALS 2

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
} Stock;

int main() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    printf("Current date and time: %s\n", asctime(t));

    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    // Initialize stocks
    stocks[num_stocks++] = (Stock) {"Apple Inc.", "AAPL", 100.00};
    stocks[num_stocks++] = (Stock) {"Microsoft Corporation", "MSFT", 150.00};
    stocks[num_stocks++] = (Stock) {"Amazon.com Inc.", "AMZN", 2000.00};

    // Print initial stock prices
    printf("\nInitial stock prices:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s (%s): $%.2f\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }

    // Simulate stock market changes
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < num_stocks; j++) {
            stocks[j].price += rand() % 21 - 10; // Randomly change stock price by up to 20%
        }
        printf("\nStock prices after %d minutes:\n", i + 1);
        for (int j = 0; j < num_stocks; j++) {
            printf("%s (%s): $%.2f\n", stocks[j].name, stocks[j].symbol, stocks[j].price);
        }
        sleep(60); // Wait for 1 minute
    }

    return 0;
}