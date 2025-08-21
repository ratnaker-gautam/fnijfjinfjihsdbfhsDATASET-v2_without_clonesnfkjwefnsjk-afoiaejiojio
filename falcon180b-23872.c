//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_HISTORY_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    int num_shares;
    double purchase_price;
    double current_price;
    int history_len;
    double history[MAX_HISTORY_LEN];
} Stock;

void init_stock(Stock* s) {
    strcpy(s->name, "");
    s->num_shares = 0;
    s->purchase_price = 0.0;
    s->current_price = 0.0;
    s->history_len = 0;
    for (int i = 0; i < MAX_HISTORY_LEN; i++) {
        s->history[i] = 0.0;
    }
}

void print_stock(Stock* s) {
    printf("Name: %s\n", s->name);
    printf("Number of shares: %d\n", s->num_shares);
    printf("Purchase price: $%.2f\n", s->purchase_price);
    printf("Current price: $%.2f\n", s->current_price);
    printf("Price history:\n");
    for (int i = 0; i < s->history_len; i++) {
        printf("$%.2f\n", s->history[i]);
    }
}

void update_stock_price(Stock* s) {
    s->current_price = rand() % 1000;
    s->history[s->history_len++] = s->current_price;
    if (s->history_len > MAX_HISTORY_LEN) {
        s->history_len = MAX_HISTORY_LEN;
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    for (int i = 0; i < MAX_STOCKS; i++) {
        init_stock(&stocks[i]);
    }

    while (true) {
        for (int i = 0; i < MAX_STOCKS; i++) {
            update_stock_price(&stocks[i]);
            print_stock(&stocks[i]);
        }
        sleep(1);
    }

    return 0;
}