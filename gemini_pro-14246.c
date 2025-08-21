//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STOCK_COUNT 10

typedef struct Stock {
    char *name;
    double price;
    double change;
} Stock;

Stock stocks[STOCK_COUNT] = {
    {"Apple", 150.0, 1.0},
    {"Microsoft", 120.0, 0.5},
    {"Amazon", 200.0, 2.0},
    {"Alphabet", 170.0, 1.5},
    {"Meta", 100.0, -1.0},
    {"Tesla", 300.0, 3.0},
    {"Nvidia", 250.0, 2.5},
    {"Intel", 50.0, -0.5},
    {"AMD", 70.0, 1.0},
    {"Qualcomm", 120.0, 1.5},
};

void print_stock(Stock *stock) {
    printf("%s: $%.2f (%.2f%%)\n", stock->name, stock->price, stock->change);
}

void print_all_stocks() {
    for (int i = 0; i < STOCK_COUNT; i++) {
        print_stock(&stocks[i]);
    }
}

void update_stock_prices() {
    for (int i = 0; i < STOCK_COUNT; i++) {
        stocks[i].price += (rand() % 5 - 2) * stocks[i].price / 100.0;
        stocks[i].change = (stocks[i].price - stocks[i].price) / stocks[i].price * 100.0;
    }
}

int main() {
    print_all_stocks();
    
    // Simulate stock market updates
    for (int i = 0; i < 10; i++) {
        update_stock_prices();
        printf("\nStock market update:\n");
        print_all_stocks();
    }

    return 0;
}