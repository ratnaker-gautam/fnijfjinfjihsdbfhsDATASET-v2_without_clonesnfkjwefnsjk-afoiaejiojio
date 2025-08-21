//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: invasive
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 20
#define MAX_DAYS 100

struct stock {
    char name[20];
    float price;
    int day;
};

void initialize_stocks(struct stock stocks[]) {
    for (int i = 0; i < MAX_STOCKS; i++) {
        strcpy(stocks[i].name, "Stock ");
        sprintf(stocks[i].name + 6, "%d", i);
        stocks[i].price = rand() % 100;
        stocks[i].day = 0;
    }
}

void print_stocks(struct stock stocks[]) {
    for (int i = 0; i < MAX_STOCKS; i++) {
        printf("%s\t%.2f\t%d days\n", stocks[i].name, stocks[i].price, stocks[i].day);
    }
}

void update_stock_prices(struct stock stocks[]) {
    for (int i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].day < MAX_DAYS) {
            stocks[i].price += (rand() % 10 - 5) / 100.0;
            stocks[i].day++;
        } else {
            stocks[i].price = rand() % 100;
            stocks[i].day = 0;
        }
    }
}

int main() {
    struct stock stocks[MAX_STOCKS];
    initialize_stocks(stocks);

    int num_days = 0;

    while (num_days < MAX_DAYS) {
        system("clear");
        printf("Day %d\n", num_days + 1);
        print_stocks(stocks);
        update_stock_prices(stocks);
        num_days++;
        sleep(1);
    }

    return 0;
}