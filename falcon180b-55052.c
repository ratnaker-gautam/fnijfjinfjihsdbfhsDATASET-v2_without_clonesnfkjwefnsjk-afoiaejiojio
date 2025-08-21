//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_DAYS 365

typedef struct {
    char name[20];
    float price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void init_stocks() {
    num_stocks = 0;
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price = 0;
    }
}

void add_stock(char* name, float price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    num_stocks++;
}

void print_stocks() {
    printf("Stocks:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: %.2f\n", stocks[i].name, stocks[i].price);
    }
}

void simulate_day() {
    for (int i = 0; i < num_stocks; i++) {
        stocks[i].price += rand() % 10 - 5;
        if (stocks[i].price < 0) {
            stocks[i].price = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    init_stocks();
    add_stock("Apple", 100);
    add_stock("Google", 200);
    add_stock("Microsoft", 300);
    print_stocks();

    for (int day = 1; day <= MAX_DAYS; day++) {
        simulate_day();
        if (day % 7 == 0) {
            printf("Week %d:\n", day / 7 + 1);
            print_stocks();
        }
    }

    return 0;
}