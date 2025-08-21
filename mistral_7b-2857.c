//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMPANIES 100
#define MAX_SYMBOL_LENGTH 10

typedef struct {
    char symbol[MAX_SYMBOL_LENGTH + 1];
    float current_price;
    float previous_closing_price;
    float change_percentage;
} Stock;

void initialize_stocks(Stock stocks[MAX_COMPANIES]);
void print_stock_table(Stock stocks[MAX_COMPANIES]);
void update_stocks(Stock stocks[MAX_COMPANIES]);

int main() {
    Stock stocks[MAX_COMPANIES];

    initialize_stocks(stocks);

    for (int i = 0; i < 10; i++) { // Simulate stock market for 10 days
        update_stocks(stocks);
        printf("\nDay %d:\n", i + 1);
        print_stock_table(stocks);
        sleep(60); // Sleep for 1 minute to simulate real-time data
    }

    return 0;
}

void initialize_stocks(Stock stocks[MAX_COMPANIES]) {
    for (int i = 0; i < MAX_COMPANIES; i++) {
        strcpy(stocks[i].symbol, "COMPANY_");
        stocks[i].current_price = 50.0;
        stocks[i].previous_closing_price = 50.0;
    }
}

void print_stock_table(Stock stocks[MAX_COMPANIES]) {
    printf("%-10s %-15s %-15s %-15s %s\n", "Symbol", "Current Price", "Previous Closing Price", "Change Percentage", "Status");

    for (int i = 0; i < MAX_COMPANIES; i++) {
        printf("%-10s $%-11.2f $%-11.2f %-10.3f %s\n", stocks[i].symbol, stocks[i].current_price, stocks[i].previous_closing_price, stocks[i].change_percentage, stocks[i].current_price > stocks[i].previous_closing_price ? "UP" : "DOWN");
    }
}

void update_stocks(Stock stocks[MAX_COMPANIES]) {
    for (int i = 0; i < MAX_COMPANIES; i++) {
        stocks[i].previous_closing_price = stocks[i].current_price;

        // Generate random price change for demonstration purposes
        stocks[i].current_price += (rand() % 5 + 1) * 0.1;

        stocks[i].change_percentage = ((stocks[i].current_price - stocks[i].previous_closing_price) / stocks[i].previous_closing_price) * 100.0;
    }
}