//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <math.h>

#define MAX_STOCK_NUM 10
#define MAX_STOCK_NAME_LENGTH 20

typedef struct Stock {
    char name[MAX_STOCK_NAME_LENGTH];
    double current_price;
    double previous_price;
    double change_percentage;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
    {"Apple Inc.", 140.5, 135.0, 4.0},
    {"Microsoft Corp.", 250.0, 240.0, 4.0},
    {"Tesla Inc.", 800.0, 780.0, 2.0},
    {"Amazon Inc.", 180.0, 175.0, 3.0},
    {"Tesla Motors Inc.", 900.0, 850.0, 5.0},
    {"Ford Motor Company", 120.0, 115.0, 4.0},
    {"General Motors Company", 100.0, 95.0, 5.0},
    {"Toyota Motor Corporation", 160.0, 150.0, 6.0},
    {"Honda Motor Company", 185.0, 170.0, 4.0},
    {"Volkswagen Group", 130.0, 125.0, 3.0}
};

void update_stock_prices() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].previous_price = stocks[i].current_price;
        stocks[i].current_price = rand() % 10 + 100.0;
        stocks[i].change_percentage = (stocks[i].current_price - stocks[i].previous_price) / stocks[i].previous_price * 100.0;
    }
}

void display_stock_summary() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        printf("%s: $%.2lf, %.2lf%% change\n", stocks[i].name, stocks[i].current_price, stocks[i].change_percentage);
    }
}

int main() {
    update_stock_prices();
    display_stock_summary();

    sleep(5);

    update_stock_prices();
    display_stock_summary();

    return 0;
}