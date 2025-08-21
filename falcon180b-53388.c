//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_STOCKS 100
#define MAX_HIST_DAYS 30

typedef struct {
    char name[20];
    double price;
    int hist_index;
    double history[MAX_HIST_DAYS];
} Stock;

void init_stock(Stock *s, char *name, double price) {
    strcpy(s->name, name);
    s->price = price;
    s->hist_index = 0;
}

void update_stock_price(Stock *s, double price) {
    s->price = price;
    s->history[s->hist_index] = price;
    s->hist_index = (s->hist_index + 1) % MAX_HIST_DAYS;
}

void print_stock_history(Stock *s) {
    printf("Stock: %s\n", s->name);
    printf("Current Price: $%.2f\n", s->price);
    printf("History:\n");
    for (int i = 0; i < MAX_HIST_DAYS; i++) {
        if (s->hist_index - i >= 0) {
            printf("Day %d: $%.2f\n", i, s->history[s->hist_index - i]);
        } else {
            printf("Day %d: N/A\n", i);
        }
    }
}

void main() {
    Stock stocks[MAX_STOCKS];

    int num_stocks = 0;

    // Initialize stocks
    init_stock(&stocks[num_stocks++], "AAPL", 150.00);
    init_stock(&stocks[num_stocks++], "GOOG", 1000.00);
    init_stock(&stocks[num_stocks++], "MSFT", 200.00);

    // Simulate stock price changes over time
    for (int i = 0; i < 40; i++) {
        for (int j = 0; j < num_stocks; j++) {
            update_stock_price(&stocks[j], stocks[j].price + (rand() % 10 - 5));
        }
        printf("\nDay %d:\n", i+1);
        for (int j = 0; j < num_stocks; j++) {
            print_stock_history(&stocks[j]);
        }
    }
}