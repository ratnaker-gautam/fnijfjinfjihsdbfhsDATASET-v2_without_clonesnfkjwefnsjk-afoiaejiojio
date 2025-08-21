//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_HISTORY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int history_len;
    double history[MAX_HISTORY_LEN];
} Stock;

void init_stock(Stock* stock) {
    stock->name[0] = '\0';
    stock->price = 0.0;
    stock->history_len = 0;
}

void add_history(Stock* stock, double price) {
    if (stock->history_len >= MAX_HISTORY_LEN) {
        return;
    }
    stock->history[stock->history_len++] = price;
}

void print_stock(Stock* stock) {
    printf("Name: %s\n", stock->name);
    printf("Price: $%.2f\n", stock->price);
    printf("History:\n");
    for (int i = 0; i < stock->history_len; i++) {
        printf("%.2f ", stock->history[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Stock stocks[MAX_STOCKS];

    int num_stocks = rand() % (MAX_STOCKS - 1) + 1;
    for (int i = 0; i < num_stocks; i++) {
        init_stock(&stocks[i]);
        stocks[i].name[0] = 'A' + i;
    }

    int num_days = rand() % 365 + 1;
    for (int day = 0; day < num_days; day++) {
        for (int i = 0; i < num_stocks; i++) {
            double change = rand() % 6 - 3;
            stocks[i].price += change;
            add_history(&stocks[i], stocks[i].price);
        }
    }

    printf("Stock Market Report\n");
    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }

    return 0;
}