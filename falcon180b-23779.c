//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of stocks to track
#define MAX_STOCKS 100

// Define the structure for a stock
typedef struct {
    char name[50];
    float price;
    float change;
    float percentage_change;
} Stock;

// Function to initialize the stock array
void init_stocks(Stock* stocks) {
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price = 0.0;
        stocks[i].change = 0.0;
        stocks[i].percentage_change = 0.0;
    }
}

// Function to update the stock prices
void update_stocks(Stock* stocks) {
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].change = stocks[i].price - stocks[i].price;
        stocks[i].percentage_change = (stocks[i].change / stocks[i].price) * 100.0;
        stocks[i].price = rand() % 1000;
    }
}

// Function to print the stock prices
void print_stocks(Stock* stocks) {
    for (int i = 0; i < MAX_STOCKS; i++) {
        printf("%s: $%.2f (%.2f%%, $%.2f)\n", stocks[i].name, stocks[i].price, stocks[i].percentage_change, stocks[i].change);
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    init_stocks(stocks);
    int choice = 0;
    while (choice!= 3) {
        printf("1. Update stock prices\n");
        printf("2. Print stock prices\n");
        printf("3. Exit program\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                update_stocks(stocks);
                break;
            case 2:
                print_stocks(stocks);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}