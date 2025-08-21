//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 50
#define MAX_SYMBOL_LEN 10
#define PRINT_WIDTH 50

typedef struct {
    char symbol[MAX_SYMBOL_LEN + 1];
    float current_price;
    float previous_close;
    float change_pct;
} Stock;

void initStocks(Stock stocks[], int num_companies) {
    for (int i = 0; i < num_companies; i++) {
        stocks[i].previous_close = 0;
        strcpy(stocks[i].symbol, "");
    }
}

void updateStockPrice(Stock *stock, float new_price) {
    stock->current_price = new_price;
    stock->change_pct = (new_price - stock->previous_close) / stock->previous_close * 100;
    stock->previous_close = new_price;
}

void printHeader() {
    printf("%-10s %-15s %-15s %-10s\n", "Symbol", "Company Name", "Current Price", "Change (%)");
    printf("----------------------------------------------------------------------------------------------\n");
}

void printStocks(Stock stocks[], int num_companies) {
    for (int i = 0; i < num_companies; i++) {
        printf("%-10s %-15s %-12.2f %-9.2f%%\n", stocks[i].symbol, stocks[i].symbol, stocks[i].current_price, stocks[i].change_pct);
    }
}

int main() {
    Stock stocks[MAX_COMPANIES];
    int num_companies = 5;

    initStocks(stocks, num_companies);

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int index = rand() % num_companies;
        float new_price = 100.0f + (rand() % 1001) / 1000.0f;

        updateStockPrice(&stocks[index], new_price);
    }

    printHeader();
    printStocks(stocks, num_companies);

    return 0;
}