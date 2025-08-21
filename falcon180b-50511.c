//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10
#define MAX_VOLUME_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    int price;
    int volume;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, int price, int volume) {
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

void display_stocks() {
    printf("Name\tSymbol\tPrice\tVolume\n");

    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s", stocks[i].name);
        printf("%-10s", stocks[i].symbol);
        printf("%-10d", stocks[i].price);
        printf("%-10d\n", stocks[i].volume);
    }
}

void sort_stocks(int (*compare)(const void*, const void*)) {
    qsort(stocks, num_stocks, sizeof(Stock), compare);
}

int compare_price(const void* a, const void* b) {
    return ((Stock*)a)->price - ((Stock*)b)->price;
}

int compare_volume(const void* a, const void* b) {
    return ((Stock*)b)->volume - ((Stock*)a)->volume;
}

int main() {
    add_stock("Apple", "AAPL", 100, 500);
    add_stock("Google", "GOOG", 200, 300);
    add_stock("Amazon", "AMZN", 300, 200);

    display_stocks();

    sort_stocks(compare_price);
    printf("\nSorted by price:\n");
    display_stocks();

    sort_stocks(compare_volume);
    printf("\nSorted by volume:\n");
    display_stocks();

    return 0;
}