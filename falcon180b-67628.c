//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_HISTORY 100

typedef struct {
    char *name;
    float price;
    int history[MAX_HISTORY];
    int history_index;
} stock;

stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char *name, float price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Too many stocks.\n");
        return;
    }
    stocks[num_stocks].name = strdup(name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].history_index = 0;
    for (int i = 0; i < MAX_HISTORY; i++) {
        stocks[num_stocks].history[i] = 0;
    }
    num_stocks++;
}

void update_stock(char *name, float price) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = price;
            stocks[i].history[++stocks[i].history_index % MAX_HISTORY] = price;
            break;
        }
    }
}

void show_stocks() {
    printf("Name\tPrice\tHistory\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\t", stocks[i].name, stocks[i].price);
        for (int j = stocks[i].history_index - 1; j >= 0 && j < MAX_HISTORY - 1; j--) {
            printf("%.2f\t", stocks[i].history[j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    add_stock("AAPL", 150.00);
    add_stock("GOOG", 700.00);
    add_stock("MSFT", 50.00);
    show_stocks();
    update_stock("AAPL", 160.00);
    show_stocks();
    update_stock("GOOG", 800.00);
    show_stocks();
    update_stock("MSFT", 55.00);
    show_stocks();
    return 0;
}