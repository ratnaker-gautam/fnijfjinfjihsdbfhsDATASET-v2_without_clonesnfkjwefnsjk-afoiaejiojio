//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10
#define MAX_VOLUME_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];
    char volume[MAX_VOLUME_LEN];
} Stock;

void print_stock(Stock *s) {
    printf("Name: %s\n", s->name);
    printf("Symbol: %s\n", s->symbol);
    printf("Price: %s\n", s->price);
    printf("Volume: %s\n", s->volume);
    printf("\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    FILE *fp = fopen("stocks.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open stocks file.\n");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (num_stocks >= MAX_STOCKS) {
            printf("Error: Maximum number of stocks reached.\n");
            break;
        }

        char *name = strtok(line, ",");
        char *symbol = strtok(NULL, ",");
        char *price = strtok(NULL, ",");
        char *volume = strtok(NULL, ",");

        if (name == NULL || symbol == NULL || price == NULL || volume == NULL) {
            printf("Error: Invalid stock data.\n");
            continue;
        }

        strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
        strncpy(stocks[num_stocks].symbol, symbol, MAX_SYMBOL_LEN);
        strncpy(stocks[num_stocks].price, price, MAX_PRICE_LEN);
        strncpy(stocks[num_stocks].volume, volume, MAX_VOLUME_LEN);

        num_stocks++;
    }

    fclose(fp);

    printf("Number of stocks: %d\n", num_stocks);

    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }

    return 0;
}