//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void add_stock(char* name, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
    stocks[num_stocks].price = price;
    num_stocks++;
}

int main() {
    srand(time(NULL));

    num_stocks = 0;
    add_stock("AAPL", 150.00);
    add_stock("GOOG", 1200.00);
    add_stock("MSFT", 100.00);
    add_stock("TSLA", 800.00);

    while (1) {
        system("clear");
        printf("Stock Market Tracker\n");
        printf("--------------------\n");

        for (int i = 0; i < num_stocks; i++) {
            printf("%-20s $%.2f\n", stocks[i].name, stocks[i].price);
        }

        printf("\nPress any key to update prices...\n");
        getchar();

        for (int i = 0; i < num_stocks; i++) {
            stocks[i].price += rand() % 10 - 5;
        }
    }

    return 0;
}