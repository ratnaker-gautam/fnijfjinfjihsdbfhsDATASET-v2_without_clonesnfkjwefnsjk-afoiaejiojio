//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_STOCKS 10
#define MAX_DAYS 365

typedef struct {
    char name[20];
    double price;
    int num_shares;
} Stock;

void generate_random_stock_data(Stock* stocks, int num_stocks) {
    srand(time(NULL));

    for (int i = 0; i < num_stocks; i++) {
        stocks[i].price = rand() % 1000;
        stocks[i].num_shares = rand() % 100;
        sprintf(stocks[i].name, "Stock %d", i + 1);
    }
}

void print_stock_data(Stock* stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        printf("Name: %s\nPrice: $%.2f\nNumber of Shares: %d\n\n", stocks[i].name, stocks[i].price, stocks[i].num_shares);
    }
}

void simulate_stock_market(Stock* stocks, int num_stocks, int num_days) {
    double total_value = 0;

    for (int i = 0; i < num_days; i++) {
        for (int j = 0; j < num_stocks; j++) {
            stocks[j].price += rand() % 50 - 25;
            total_value += stocks[j].price * stocks[j].num_shares;
        }
    }

    printf("Total Value: $%.2f\n", total_value);
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = rand() % MAX_STOCKS + 1;

    generate_random_stock_data(stocks, num_stocks);
    print_stock_data(stocks, num_stocks);
    simulate_stock_market(stocks, num_stocks, MAX_DAYS);

    return 0;
}