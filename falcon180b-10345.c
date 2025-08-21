//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STOCKS 50
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10
#define MAX_CHANGE_LEN 10
#define MAX_PERCENT_CHANGE_LEN 10
#define MAX_LAST_UPDATE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];
    char change[MAX_CHANGE_LEN];
    char percent_change[MAX_PERCENT_CHANGE_LEN];
    char last_update[MAX_LAST_UPDATE_LEN];
} stock;

stock stocks[MAX_STOCKS];

int stock_count = 0;

void add_stock(char* name, char* symbol, char* price, char* change, char* percent_change, char* last_update) {
    if (stock_count >= MAX_STOCKS) {
        printf("Error: Stock list is full.\n");
        return;
    }

    strncpy(stocks[stock_count].name, name, MAX_NAME_LEN);
    strncpy(stocks[stock_count].symbol, symbol, MAX_SYMBOL_LEN);
    strncpy(stocks[stock_count].price, price, MAX_PRICE_LEN);
    strncpy(stocks[stock_count].change, change, MAX_CHANGE_LEN);
    strncpy(stocks[stock_count].percent_change, percent_change, MAX_PERCENT_CHANGE_LEN);
    strncpy(stocks[stock_count].last_update, last_update, MAX_LAST_UPDATE_LEN);

    stock_count++;
}

void display_stocks() {
    printf("Stock Name\tSymbol\tPrice\tChange\tPercent Change\tLast Update\n");
    for (int i = 0; i < stock_count; i++) {
        printf("%-20s %-10s %-10s %-10s %-10s %-20s\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].change, stocks[i].percent_change, stocks[i].last_update);
    }
}

int main() {
    add_stock("Google", "GOOG", "1234.56", "+5.67", "+0.46%", "2021-10-01");
    add_stock("Apple", "AAPL", "9876.54", "-3.21", "-0.03%", "2021-09-30");
    add_stock("Amazon", "AMZN", "5555.55", "+1.23", "+0.02%", "2021-09-29");

    display_stocks();

    return 0;
}