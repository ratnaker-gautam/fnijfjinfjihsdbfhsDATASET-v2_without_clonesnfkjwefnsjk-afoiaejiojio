//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100

typedef struct {
    char *symbol;
    double price;
    int volume;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char *symbol, double price, int volume) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Too many stocks\n");
        return;
    }

    stocks[num_stocks].symbol = strdup(symbol);
    stocks[num_stocks].price = price;
    stocks[num_stocks].volume = volume;

    num_stocks++;
}

void print_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f (%d)\n", stocks[i].symbol, stocks[i].price, stocks[i].volume);
    }
}

void sort_stocks_by_price() {
    for (int i = 0; i < num_stocks - 1; i++) {
        for (int j = i + 1; j < num_stocks; j++) {
            if (stocks[i].price > stocks[j].price) {
                Stock temp = stocks[i];
                stocks[i] = stocks[j];
                stocks[j] = temp;
            }
        }
    }
}

void sort_stocks_by_volume() {
    for (int i = 0; i < num_stocks - 1; i++) {
        for (int j = i + 1; j < num_stocks; j++) {
            if (stocks[i].volume > stocks[j].volume) {
                Stock temp = stocks[i];
                stocks[i] = stocks[j];
                stocks[j] = temp;
            }
        }
    }
}

void free_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        free(stocks[i].symbol);
    }
}

int main() {
    add_stock("AAPL", 123.45, 10000);
    add_stock("GOOG", 987.65, 5000);
    add_stock("MSFT", 234.56, 8000);
    add_stock("AMZN", 1111.11, 6000);

    print_stocks();

    printf("\nSorting by price:\n");
    sort_stocks_by_price();
    print_stocks();

    printf("\nSorting by volume:\n");
    sort_stocks_by_volume();
    print_stocks();

    free_stocks();

    return 0;
}