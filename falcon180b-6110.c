//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_HISTORY_SIZE 100
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double price;
    int history_size;
    double history[MAX_HISTORY_SIZE];
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void add_stock(char *name, char *symbol, double price) {
    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    stocks[num_stocks].history_size = 0;
    num_stocks++;
}

void update_stock_price(char *symbol, double price) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            stocks[i].history[stocks[i].history_size++] = price;
            if (stocks[i].history_size > MAX_HISTORY_SIZE) {
                stocks[i].history_size = MAX_HISTORY_SIZE;
            }
            break;
        }
    }
}

void print_stock_info(int index) {
    printf("Name: %s\n", stocks[index].name);
    printf("Symbol: %s\n", stocks[index].symbol);
    printf("Price: $%.2f\n", stocks[index].price);
    printf("History:\n");
    int i;
    for (i = 0; i < stocks[index].history_size; i++) {
        printf("$%.2f ", stocks[index].history[i]);
    }
    printf("\n");
}

void print_stocks() {
    printf("Stocks:\n");
    int i;
    for (i = 0; i < num_stocks; i++) {
        print_stock_info(i);
    }
}

int main() {
    add_stock("Apple Inc.", "AAPL", 150.00);
    add_stock("Microsoft Corporation", "MSFT", 200.00);
    add_stock("Alphabet Inc.", "GOOGL", 1200.00);

    update_stock_price("AAPL", 160.00);
    update_stock_price("MSFT", 210.00);

    print_stocks();

    return 0;
}