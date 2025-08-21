//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100

struct stock {
    char symbol[10];
    double price;
    double change;
    double volume;
};

struct stock portfolio[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char *symbol, double price, double change, double volume) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Portfolio is full.\n");
        return;
    }

    strcpy(portfolio[num_stocks].symbol, symbol);
    portfolio[num_stocks].price = price;
    portfolio[num_stocks].change = change;
    portfolio[num_stocks].volume = volume;

    num_stocks++;
}

void print_portfolio() {
    printf("My Portfolio:\n");
    printf("----------------------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-10s\n", "Symbol", "Price", "Change", "Volume");
    printf("----------------------------------------------------------------\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-10s $%-10.2f $%-10.2f %10.2f\n",
            portfolio[i].symbol,
            portfolio[i].price,
            portfolio[i].change,
            portfolio[i].volume);
    }
    printf("----------------------------------------------------------------\n");
}

void main() {
    // Add some sample stocks to the portfolio
    add_stock("AAPL", 150.00, 0.50, 1000000.00);
    add_stock("GOOG", 1000.00, -5.00, 500000.00);
    add_stock("AMZN", 2000.00, 10.00, 250000.00);

    // Print the portfolio
    print_portfolio();
}