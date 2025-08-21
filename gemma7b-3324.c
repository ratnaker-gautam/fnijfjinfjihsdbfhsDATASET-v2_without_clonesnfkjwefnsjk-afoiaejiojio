//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_STOCK_NUM 100

typedef struct Stock {
    char name[20];
    double current_price;
    double previous_price;
    double change_percentage;
} Stock;

Stock stocks[MAX_STOCK_NUM];

void update_stock_prices(void) {
    // Simulate fetching stock prices from a live source
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].current_price = rand() % 1000;
    }
}

void calculate_stock_changes(void) {
    // Calculate percentage change for each stock
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].change_percentage = (stocks[i].current_price - stocks[i].previous_price) / stocks[i].previous_price * 100.0;
    }
}

void display_stock_summary(void) {
    // Print stock information
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        printf("%s: $%.2f, %%.2f%% change\n", stocks[i].name, stocks[i].current_price, stocks[i].change_percentage);
    }
}

int main() {
    // Initialize the stock array
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].current_price = 0.0;
        stocks[i].previous_price = 0.0;
        stocks[i].change_percentage = 0.0;
    }

    // Update stock prices
    update_stock_prices();

    // Calculate stock changes
    calculate_stock_changes();

    // Display stock summary
    display_stock_summary();

    return 0;
}