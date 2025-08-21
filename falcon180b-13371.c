//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int volume;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, double price, int volume) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    stocks[num_stocks].volume = volume;

    num_stocks++;
}

void update_stock(int index, double price, int volume) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    stocks[index].price = price;
    stocks[index].volume = volume;
}

void delete_stock(int index) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    for (int i = index; i < num_stocks - 1; i++) {
        stocks[i] = stocks[i + 1];
    }

    num_stocks--;
}

void display_stocks() {
    printf("Name\tSymbol\tPrice\tVolume\n");

    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%-10s\t%.2f\t%d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].volume);
    }
}

int main() {
    srand(time(NULL));

    add_stock("Google", "GOOG", 1000.00, 500000);
    add_stock("Apple", "AAPL", 2000.00, 1000000);
    add_stock("Microsoft", "MSFT", 3000.00, 2000000);

    display_stocks();

    update_stock(1, 2500.00, 1500000);

    display_stocks();

    delete_stock(2);

    display_stocks();

    return 0;
}