//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_STOCK_NUM 10
#define UPDATE_INTERVAL 5

typedef struct Stock {
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
    {"Apple Inc.", 145.23, 142.00, 3.23},
    {"Microsoft Corp.", 250.12, 248.00, 2.12},
    {"Amazon Inc.", 120.50, 118.00, 2.50},
    {"Tesla Inc.", 101.00, 98.00, 3.00},
    {"Netflix Inc.", 220.00, 218.00, 2.00},
    {"Alphabet Inc.", 210.00, 208.00, 2.00},
    {"Intel Corp.", 180.00, 178.00, 2.00},
    {"Johnson & Johnson", 160.00, 158.00, 2.00},
    {"Visa Inc.", 230.00, 228.00, 2.00},
    {"Mastercard Inc.", 260.00, 258.00, 2.00}
};

void updateStockPrices() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].previousPrice = stocks[i].currentPrice;
        stocks[i].currentPrice = rand() % 10 + 100;
        stocks[i].change = stocks[i].currentPrice - stocks[i].previousPrice;
    }
}

void displayStockList() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        printf("%s: %.2lf, Change: %.2lf\n", stocks[i].name, stocks[i].currentPrice, stocks[i].change);
    }
}

int main() {
    updateStockPrices();
    displayStockList();

    sleep(UPDATE_INTERVAL);

    updateStockPrices();
    displayStockList();

    return 0;
}