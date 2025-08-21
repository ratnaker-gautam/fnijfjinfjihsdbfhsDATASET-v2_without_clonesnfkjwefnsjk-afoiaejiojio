//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Types
typedef struct {
    char *name;
    double price;
} Stock;

// Constants
const int NUM_STOCKS = 5;

// Romeo's stocks
const char *ROMEO_STOCKS[] = { "AAPL", "GOOG", "MSFT", "AMZN", "TSLA" };

// Juliet's stocks
const char *JULIET_STOCKS[] = { "FB", "INTC", "NFLX", "NVDA", "DIS" };

// Functions
void print_stocks(const Stock *stocks, int num_stocks);
void compare_stocks(const Stock *romeo_stocks, const Stock *juliet_stocks, int num_stocks);

int main() {
    // Romeo's stocks
    Stock romeo_stocks[NUM_STOCKS];
    for (int i = 0; i < NUM_STOCKS; i++) {
        romeo_stocks[i].name = ROMEO_STOCKS[i];
        romeo_stocks[i].price = (rand() % 100) + 100;
    }

    // Juliet's stocks
    Stock juliet_stocks[NUM_STOCKS];
    for (int i = 0; i < NUM_STOCKS; i++) {
        juliet_stocks[i].name = JULIET_STOCKS[i];
        juliet_stocks[i].price = (rand() % 100) + 100;
    }

    // Print Romeo's stocks
    printf("Romeo's stocks:\n");
    print_stocks(romeo_stocks, NUM_STOCKS);

    // Print Juliet's stocks
    printf("Juliet's stocks:\n");
    print_stocks(juliet_stocks, NUM_STOCKS);

    // Compare Romeo's and Juliet's stocks
    printf("Comparison of Romeo's and Juliet's stocks:\n");
    compare_stocks(romeo_stocks, juliet_stocks, NUM_STOCKS);

    return 0;
}

void print_stocks(const Stock *stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f\n", stocks[i].name, stocks[i].price);
    }
    printf("\n");
}

void compare_stocks(const Stock *romeo_stocks, const Stock *juliet_stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        if (romeo_stocks[i].price > juliet_stocks[i].price) {
            printf("%s loves %s more than %s.\n", "Romeo", romeo_stocks[i].name, juliet_stocks[i].name);
        } else if (romeo_stocks[i].price < juliet_stocks[i].price) {
            printf("%s loves %s more than %s.\n", "Juliet", juliet_stocks[i].name, romeo_stocks[i].name);
        } else {
            printf("%s and %s love %s equally.\n", "Romeo", "Juliet", romeo_stocks[i].name);
        }
    }
}