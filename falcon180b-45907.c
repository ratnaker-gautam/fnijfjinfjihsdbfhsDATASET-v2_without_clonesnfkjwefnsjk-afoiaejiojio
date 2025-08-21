//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_PRICE_HISTORY 100

typedef struct {
    char name[20];
    float current_price;
    float price_history[MAX_PRICE_HISTORY];
    int history_index;
} Stock;

void init_stock(Stock* s, char* name, float price) {
    strcpy(s->name, name);
    s->current_price = price;
    s->history_index = 0;
}

void update_stock_price(Stock* s, float price) {
    s->current_price = price;
    s->price_history[s->history_index] = price;
    s->history_index = (s->history_index + 1) % MAX_PRICE_HISTORY;
}

void print_stock_info(Stock* s) {
    printf("Name: %s\n", s->name);
    printf("Current Price: $%.2f\n", s->current_price);
    printf("Price History:\n");
    for (int i = 0; i < MAX_PRICE_HISTORY; i++) {
        if (s->price_history[i]!= 0) {
            printf("$%.2f on %s\n", s->price_history[i], ctime(&i));
        }
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    srand(time(NULL));

    init_stock(&stocks[num_stocks], "AAPL", 100.00);
    num_stocks++;
    init_stock(&stocks[num_stocks], "GOOG", 500.00);
    num_stocks++;
    init_stock(&stocks[num_stocks], "MSFT", 75.00);
    num_stocks++;

    while (1) {
        for (int i = 0; i < num_stocks; i++) {
            update_stock_price(&stocks[i], rand() % 101);
            print_stock_info(&stocks[i]);
        }
        sleep(5);
    }

    return 0;
}