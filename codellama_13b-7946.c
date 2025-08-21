//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: expert-level
/*
 * Stock Market Tracker
 *
 * A program that tracks the stock market and alerts the user when a stock
 * reaches a certain price threshold.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_NAME_LENGTH 32
#define MAX_PRICE 1000

struct Stock {
    char name[MAX_NAME_LENGTH];
    int price;
};

int main() {
    struct Stock stocks[MAX_STOCKS];
    int num_stocks = 0;
    int price_threshold = 100;
    int i;

    // Initialize stocks
    for (i = 0; i < MAX_STOCKS; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].price = 0;
    }

    // Add stocks
    while (num_stocks < MAX_STOCKS) {
        printf("Enter stock name (empty to stop): ");
        fgets(stocks[num_stocks].name, MAX_NAME_LENGTH, stdin);
        if (stocks[num_stocks].name[0] == '\0') {
            break;
        }
        stocks[num_stocks].price = rand() % MAX_PRICE;
        num_stocks++;
    }

    // Display stocks
    for (i = 0; i < num_stocks; i++) {
        printf("%s: %d\n", stocks[i].name, stocks[i].price);
    }

    // Track stocks
    while (1) {
        // Update prices
        for (i = 0; i < num_stocks; i++) {
            stocks[i].price = rand() % MAX_PRICE;
        }

        // Check if any stocks reached the threshold
        for (i = 0; i < num_stocks; i++) {
            if (stocks[i].price >= price_threshold) {
                printf("Stock %s reached threshold of %d\n", stocks[i].name, price_threshold);
            }
        }

        // Sleep for a minute
        sleep(60);
    }

    return 0;
}