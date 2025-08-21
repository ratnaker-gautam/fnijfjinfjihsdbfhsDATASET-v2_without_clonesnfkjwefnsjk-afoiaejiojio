//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_SYMBOLS 10
#define MAX_PRICES 1000

typedef struct {
    char symbol[MAX_SYMBOLS];
    double price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void add_stock(char* symbol, double price) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            return;
        }
    }
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    num_stocks++;
}

void remove_stock(char* symbol) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            memmove(&stocks[i], &stocks[i+1], sizeof(Stock) * (num_stocks - i - 1));
            num_stocks--;
            return;
        }
    }
    printf("Error: Stock not found.\n");
}

void print_stocks() {
    int i;
    for (i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f\n", stocks[i].symbol, stocks[i].price);
    }
}

int main() {
    char input[100];
    while (1) {
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "exit") == 0) {
            break;
        } else if (strcmp(input, "add") == 0) {
            char symbol[MAX_SYMBOLS];
            double price;
            sscanf(input, "add %s $%.2f", symbol, &price);
            add_stock(symbol, price);
        } else if (strcmp(input, "remove") == 0) {
            char symbol[MAX_SYMBOLS];
            sscanf(input, "remove %s", symbol);
            remove_stock(symbol);
        } else if (strcmp(input, "print") == 0) {
            print_stocks();
        }
    }
    return 0;
}