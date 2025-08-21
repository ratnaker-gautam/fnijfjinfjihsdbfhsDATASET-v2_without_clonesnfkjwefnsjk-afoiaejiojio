//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_HISTORY 100

typedef struct {
    char symbol[10];
    char name[50];
    double price;
} Stock;

typedef struct {
    Stock stock;
    time_t date;
} History;

Stock stocks[MAX_STOCKS];
History history[MAX_HISTORY];
int num_stocks = 0;
int num_history = 0;

void add_stock(char* symbol, char* name, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    strcpy(stocks[num_stocks].symbol, symbol);
    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    num_stocks++;
}

void add_history(Stock* stock) {
    if (num_history >= MAX_HISTORY) {
        printf("Error: Maximum number of history entries reached.\n");
        return;
    }
    history[num_history].stock = *stock;
    time(&history[num_history].date);
    num_history++;
}

void display_stocks() {
    printf("Stocks:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s - %s - %.2f\n", stocks[i].symbol, stocks[i].name, stocks[i].price);
    }
}

void display_history() {
    printf("\nHistory:\n");
    for (int i = 0; i < num_history; i++) {
        printf("%s - %.2f - %s\n", history[i].stock.symbol, history[i].stock.price, ctime(&history[i].date));
    }
}

int main() {
    add_stock("AAPL", "Apple Inc.", 150.50);
    add_stock("MSFT", "Microsoft Corporation", 246.49);
    add_stock("GOOG", "Alphabet Inc.", 1742.50);
    add_stock("AMZN", "Amazon.com Inc.", 3456.78);

    display_stocks();

    add_history(&stocks[0]);
    add_history(&stocks[1]);
    add_history(&stocks[2]);
    add_history(&stocks[3]);

    display_history();

    return 0;
}