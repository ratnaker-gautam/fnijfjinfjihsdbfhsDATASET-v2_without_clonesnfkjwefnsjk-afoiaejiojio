//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    float price;
} Stock;

void generateRandomStock(Stock* s) {
    srand(time(NULL));
    int len = rand() % MAX_NAME_LEN + 1;
    for (int i = 0; i < len; i++) {
        s->name[i] = rand() % 26 + 'a';
    }
    s->name[len] = '\0';

    len = rand() % MAX_SYMBOL_LEN + 1;
    for (int i = 0; i < len; i++) {
        s->symbol[i] = rand() % 26 + 'A';
    }
    s->symbol[len] = '\0';

    s->price = rand() % 1000 + 1;
}

void printStock(Stock s) {
    printf("Name: %s\n", s.name);
    printf("Symbol: %s\n", s.symbol);
    printf("Price: $%.2f\n\n", s.price);
}

int main() {
    Stock stocks[NUM_STOCKS];

    for (int i = 0; i < NUM_STOCKS; i++) {
        generateRandomStock(&stocks[i]);
    }

    printf("Stock Market Tracker\n");
    for (int i = 0; i < NUM_STOCKS; i++) {
        printStock(stocks[i]);
    }

    return 0;
}