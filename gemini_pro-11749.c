//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define STOCK_COUNT 10

typedef struct {
    char *name;
    double price;
    double change;
} Stock;

Stock stocks[STOCK_COUNT];

void init_stocks() {
    for (int i = 0; i < STOCK_COUNT; i++) {
        stocks[i].name = malloc(16);
        sprintf(stocks[i].name, "Stock %d", i + 1);
        stocks[i].price = rand() % 10000 / 100.0;
        stocks[i].change = 0.0;
    }
}

void update_stocks() {
    for (int i = 0; i < STOCK_COUNT; i++) {
        double change = (rand() % 200 - 100) / 100.0;
        stocks[i].price += change;
        stocks[i].change = change;
    }
}

void print_stocks() {
    printf("================================================================================\n");
    printf("Name\t\tPrice\t\tChange\n");
    printf("================================================================================\n");
    for (int i = 0; i < STOCK_COUNT; i++) {
        printf("%s\t\t%.2f\t\t%.2f%%\n", stocks[i].name, stocks[i].price, stocks[i].change * 100);
    }
}

int main() {
    srand(time(NULL));

    init_stocks();

    while (1) {
        update_stocks();
        print_stocks();
        sleep(1);
    }

    return 0;
}