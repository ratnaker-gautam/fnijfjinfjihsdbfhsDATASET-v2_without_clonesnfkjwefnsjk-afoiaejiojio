//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STOCKS 3
#define MAX_PRICE_LEN 20

typedef struct {
    char name[MAX_PRICE_LEN];
    double price;
} stock;

stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(const char *name, double price) {
    if (num_stocks == MAX_STOCKS) {
        fprintf(stderr, "Error: Too many stocks\n");
        exit(1);
    }
    strncpy(stocks[num_stocks].name, name, MAX_PRICE_LEN);
    stocks[num_stocks].price = price;
    num_stocks++;
}

void remove_stock(int index) {
    if (index < 0 || index >= num_stocks) {
        fprintf(stderr, "Error: Invalid stock index\n");
        exit(1);
    }
    for (int i = index; i < num_stocks - 1; i++) {
        stocks[i] = stocks[i + 1];
    }
    num_stocks--;
}

void update_price(int index, double new_price) {
    if (index < 0 || index >= num_stocks) {
        fprintf(stderr, "Error: Invalid stock index\n");
        exit(1);
    }
    stocks[index].price = new_price;
}

void print_stocks() {
    printf("Stock Name  Price\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s %f\n", stocks[i].name, stocks[i].price);
    }
}

int main() {
    srand(time(NULL)); // seed random number generator

    add_stock("Apple", 0.0);
    add_stock("Microsoft", 0.0);
    add_stock("Amazon", 0.0);

    for (int i = 0; i < MAX_PRICE_LEN; i++) {
        stocks[0].name[i] = 'A';
        stocks[1].name[i] = 'M';
        stocks[2].name[i] = 'Z';
    }

    printf("Stock Prices:\n");
    print_stocks();

    for (int i = 0; i < MAX_PRICE_LEN; i++) {
        stocks[0].price = (double)rand() / (double)RAND_MAX;
        stocks[1].price = (double)rand() / (double)RAND_MAX;
        stocks[2].price = (double)rand() / (double)RAND_MAX;
    }

    printf("New Stock Prices:\n");
    print_stocks();

    remove_stock(0);
    update_price(1, stocks[1].price * 1.1);

    printf("Remaining Stock Prices:\n");
    print_stocks();

    return 0;
}