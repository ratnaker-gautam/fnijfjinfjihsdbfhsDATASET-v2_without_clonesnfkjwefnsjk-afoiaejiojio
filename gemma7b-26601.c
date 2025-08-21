//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_STOCK_NUM 10

typedef struct Stock {
    char name[20];
    double price;
    double previous_price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
    {"Apple", 150.0, 148.0, 100},
    {"Microsoft", 220.0, 218.0, 50},
    {"Amazon", 170.0, 168.0, 75},
    {"Tesla", 250.0, 245.0, 20},
    {"Google", 200.0, 198.0, 125},
    {"Intel", 120.0, 118.0, 80},
    {"Sony", 160.0, 158.0, 90},
    {"IBM", 180.0, 178.0, 65},
    {"Oracle", 190.0, 188.0, 40},
    {"Boeing", 230.0, 228.0, 15}
};

void update_stock_prices() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].previous_price = stocks[i].price;
        stocks[i].price = rand() % 10 + 100.0;
    }
}

void display_stocks() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        printf("%s: $%.2lf (Previous: $%.2lf), Qty: %d\n", stocks[i].name, stocks[i].price, stocks[i].previous_price, stocks[i].quantity);
    }
}

int main() {
    update_stock_prices();
    display_stocks();

    sleep(1);

    update_stock_prices();
    display_stocks();

    return 0;
}