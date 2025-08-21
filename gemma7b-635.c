//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_STOCK_NUM 10

typedef struct Stock
{
    char name[20];
    double current_price;
    double previous_price;
    double change;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
    {"Apple Inc.", 140.25, 142.50, -2.25},
    {"Microsoft Corp.", 250.00, 248.75, 1.25},
    {"Amazon Inc.", 120.00, 121.25, -1.25},
    {"Tesla Motors Inc.", 90.00, 89.50, 0.50},
    {"Google Inc.", 220.00, 222.25, -2.25},
    {"Ford Motor Company", 160.00, 162.00, -2.00},
    {"Toyota Motor Corporation", 180.00, 182.50, -2.50},
    {"Honda Motor Company", 190.00, 192.00, -2.00},
    {"Chrysler Group LLC", 125.00, 126.25, -1.25},
    {"General Motors Company", 150.00, 152.00, -2.00}
};

void update_stock_prices()
{
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].previous_price = stocks[i].current_price;
        stocks[i].current_price = rand() % 10 + 100.00;
        stocks[i].change = stocks[i].current_price - stocks[i].previous_price;
    }
}

int main()
{
    update_stock_prices();

    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        printf("%s: $%.2lf, Change: $%.2lf\n", stocks[i].name, stocks[i].current_price, stocks[i].change);
    }

    sleep(2);

    update_stock_prices();

    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        printf("%s: $%.2lf, Change: $%.2lf\n", stocks[i].name, stocks[i].current_price, stocks[i].change);
    }

    return 0;
}