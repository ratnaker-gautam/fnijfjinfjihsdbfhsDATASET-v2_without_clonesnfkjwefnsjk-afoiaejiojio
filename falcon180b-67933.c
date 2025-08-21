//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_STOCKS 10
#define NUM_DAYS 30

typedef struct {
    char name[20];
    double price;
    double change;
    double percent_change;
} stock_t;

stock_t stocks[NUM_STOCKS];

void init_stocks() {
    for (int i = 0; i < NUM_STOCKS; i++) {
        stocks[i].price = rand() % 1000;
        stocks[i].change = 0;
        stocks[i].percent_change = 0;
        sprintf(stocks[i].name, "Stock %d", i + 1);
    }
}

void print_stocks() {
    for (int i = 0; i < NUM_STOCKS; i++) {
        printf("%-20s $%.2f ($%.2f, %.2f%%)\n", stocks[i].name, stocks[i].price, stocks[i].change, stocks[i].percent_change);
    }
}

void update_stocks() {
    for (int i = 0; i < NUM_STOCKS; i++) {
        stocks[i].change = rand() % 50 - 25;
        stocks[i].percent_change = (stocks[i].change / stocks[i].price) * 100;
        stocks[i].price += stocks[i].change;
    }
}

int main() {
    srand(time(NULL));
    init_stocks();

    for (int day = 1; day <= NUM_DAYS; day++) {
        printf("Day %d:\n", day);
        print_stocks();
        update_stocks();
        printf("\n");
    }

    return 0;
}