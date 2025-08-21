//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX_STOCKS 100
#define MAX_PRICE_HISTORY 100

typedef struct {
    char name[20];
    int price;
    int price_history[MAX_PRICE_HISTORY];
    int num_history;
} Stock;

void initialize_stock(Stock *s, char *name, int price) {
    strcpy(s->name, name);
    s->price = price;
    s->num_history = 0;
}

void update_stock_price(Stock *s, int price) {
    s->price = price;
    s->price_history[s->num_history++] = price;
}

void print_stock_history(Stock *s) {
    printf("Price history for %s:\n", s->name);
    for (int i = 0; i < s->num_history; i++) {
        printf("%d\n", s->price_history[i]);
    }
}

int main() {
    Stock stocks[MAX_STOCKS];

    // Initialize stocks
    initialize_stock(&stocks[0], "AAPL", 100);
    initialize_stock(&stocks[1], "GOOG", 50);
    initialize_stock(&stocks[2], "MSFT", 25);

    // Simulate stock market
    update_stock_price(&stocks[0], 105);
    update_stock_price(&stocks[1], 55);
    update_stock_price(&stocks[2], 30);

    // Print stock history
    print_stock_history(&stocks[0]);
    print_stock_history(&stocks[1]);
    print_stock_history(&stocks[2]);

    return 0;
}