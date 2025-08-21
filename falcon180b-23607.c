//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define MAX_STOCKS 1000
#define MAX_HISTORY 1000
#define MAX_NAME 100

typedef struct {
    char name[MAX_NAME];
    double price;
    int volume;
    time_t timestamp;
} stock_t;

typedef struct {
    int num_stocks;
    stock_t stocks[MAX_STOCKS];
} stock_history_t;

void add_stock(stock_history_t* history, const char* name, double price, int volume) {
    if (history->num_stocks >= MAX_STOCKS) {
        printf("Error: Stock history is full.\n");
        return;
    }
    strncpy(history->stocks[history->num_stocks].name, name, MAX_NAME);
    history->stocks[history->num_stocks].price = price;
    history->stocks[history->num_stocks].volume = volume;
    history->stocks[history->num_stocks].timestamp = time(NULL);
    history->num_stocks++;
}

void print_stock_history(stock_history_t* history) {
    printf("Stock History:\n");
    for (int i = 0; i < history->num_stocks; i++) {
        printf("%-20s $%.2f %d %s\n", history->stocks[i].name, history->stocks[i].price, history->stocks[i].volume, ctime(&history->stocks[i].timestamp));
    }
}

int main() {
    stock_history_t history;
    history.num_stocks = 0;

    while (true) {
        printf("Enter a stock name (or type 'history' to view history): ");
        char input[MAX_NAME];
        scanf("%s", input);

        if (strcmp(input, "history") == 0) {
            print_stock_history(&history);
        } else {
            double price;
            int volume;
            printf("Enter the stock price: ");
            scanf("%lf", &price);
            printf("Enter the stock volume: ");
            scanf("%d", &volume);
            add_stock(&history, input, price, volume);
        }
    }

    return 0;
}