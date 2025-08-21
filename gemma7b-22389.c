//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCK_NUM 10
#define MAX_TRADE_NUM 100

typedef struct Stock {
    char name[20];
    int price;
    int quantity;
} Stock;

typedef struct Trade {
    Stock stock;
    int buy_sell; // 0 for buy, 1 for sell
    int quantity;
    int price;
} Trade;

Stock stocks[MAX_STOCK_NUM];
Trade trades[MAX_TRADE_NUM];

void update_stock(Stock *stock, int new_price) {
    stock->price = new_price;
}

void update_trade(Trade *trade, int new_quantity, int new_price) {
    trade->quantity = new_quantity;
    trade->price = new_price;
}

void generate_trades() {
    time_t t = time(NULL);
    srand(t);

    for (int i = 0; i < MAX_TRADE_NUM; i++) {
        trades[i].stock = stocks[rand() % MAX_STOCK_NUM];
        trades[i].buy_sell = rand() % 2;
        trades[i].quantity = rand() % 100;
        trades[i].price = rand() % 1000;
    }
}

void display_stocks() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        printf("%s: %d, %d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

void display_trades() {
    for (int i = 0; i < MAX_TRADE_NUM; i++) {
        printf("%s: %d, %d, %d\n", trades[i].stock.name, trades[i].quantity, trades[i].price, trades[i].buy_sell);
    }
}

int main() {
    // Initialize stocks and trades
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].price = 0;
        stocks[i].quantity = 0;
    }

    for (int i = 0; i < MAX_TRADE_NUM; i++) {
        trades[i].stock.name[0] = '\0';
        trades[i].quantity = 0;
        trades[i].price = 0;
        trades[i].buy_sell = 0;
    }

    // Generate trades
    generate_trades();

    // Display stocks
    display_stocks();

    // Display trades
    display_trades();

    return 0;
}