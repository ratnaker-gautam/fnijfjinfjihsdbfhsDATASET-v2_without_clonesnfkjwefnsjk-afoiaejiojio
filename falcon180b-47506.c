//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 20
#define MAX_VOLUME_LEN 20
#define MAX_CHANGE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];
    char volume[MAX_VOLUME_LEN];
    char change[MAX_CHANGE_LEN];
} stock_t;

void print_stock(stock_t* s) {
    printf("%-50s %-10s %-20s %-20s %-20s\n", s->name, s->symbol, s->price, s->volume, s->change);
}

int main() {
    stock_t stocks[MAX_STOCKS];
    int num_stocks = 0;
    char line[1024];

    FILE* fp = fopen("stocks.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open stocks file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (num_stocks >= MAX_STOCKS) {
            printf("Error: too many stocks.\n");
            fclose(fp);
            return 1;
        }

        char* name = strtok(line, ",");
        char* symbol = strtok(NULL, ",");
        char* price_str = strtok(NULL, ",");
        char* volume_str = strtok(NULL, ",");
        char* change_str = strtok(NULL, ",");

        if (name == NULL || symbol == NULL || price_str == NULL || volume_str == NULL || change_str == NULL) {
            printf("Error: invalid stock data.\n");
            fclose(fp);
            return 1;
        }

        strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
        strncpy(stocks[num_stocks].symbol, symbol, MAX_SYMBOL_LEN);
        strncpy(stocks[num_stocks].price, price_str, MAX_PRICE_LEN);
        strncpy(stocks[num_stocks].volume, volume_str, MAX_VOLUME_LEN);
        strncpy(stocks[num_stocks].change, change_str, MAX_CHANGE_LEN);

        num_stocks++;
    }

    fclose(fp);

    printf("Name\tSymbol\tPrice\tVolume\tChange\n");
    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }

    return 0;
}