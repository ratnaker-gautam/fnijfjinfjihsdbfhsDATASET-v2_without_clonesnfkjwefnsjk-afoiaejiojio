//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100

typedef struct {
    char name[50];
    float price;
    float change;
} Stock;

void print_header() {
    printf("\n--------------------------------------------\n");
    printf("|  Stock Market Tracker                    |\n");
    printf("--------------------------------------------\n");
    printf("|  Symbol  |   Price    |   Change (%)    |\n");
    printf("--------------------------------------------\n");
}

void print_stock(Stock stock) {
    printf("|  %-6s  |  %8.2f  |      %+6.2f      |\n", stock.name, stock.price, stock.change);
}

void update_stock(Stock *stock) {
    float change = ((rand() % 2000 - 1000) / 100.0); // Simulate a price change between -10 and +10
    stock->price += change;
    stock->change = (change / stock->price) * 100; // Calculate percentage change
}

void display_stocks(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        print_stock(stocks[i]);
    }
}

void initialize_stocks(Stock stocks[]) {
    strcpy(stocks[0].name, "AAPL");
    stocks[0].price = 150.00;
    
    strcpy(stocks[1].name, "GOOGL");
    stocks[1].price = 2800.00;
    
    strcpy(stocks[2].name, "AMZN");
    stocks[2].price = 3400.00;

    strcpy(stocks[3].name, "MSFT");
    stocks[3].price = 299.00;

    strcpy(stocks[4].name, "TSLA");
    stocks[4].price = 730.00;
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Stock stocks[MAX_STOCKS];
    int stock_count = 5; // Initialize with 5 stocks

    initialize_stocks(stocks);
    
    while (1) {
        print_header();
        display_stocks(stocks, stock_count);

        printf("--------------------------------------------\n");
        printf("Press 'u' to update prices, 'q' to quit: ");
        int ch = getchar();
        while(getchar() != '\n'); // clear the input buffer
        
        if (ch == 'u') {
            for (int i = 0; i < stock_count; i++) {
                update_stock(&stocks[i]);
            }
        } else if (ch == 'q') {
            printf("Exiting the Stock Market Tracker. Thank you!\n");
            break;
        } else {
            printf("Invalid option. Please try again.\n");
        }
        
        // Clear the screen (works on Linux)
        printf("\033[H\033[J");
    }

    return 0;
}