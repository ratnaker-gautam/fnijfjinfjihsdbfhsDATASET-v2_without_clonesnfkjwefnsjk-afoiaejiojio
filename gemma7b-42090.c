//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCK_NUM 10
#define STOCK_NAME_LEN 20

typedef struct Stock
{
    char name[STOCK_NAME_LEN];
    double current_price;
    double previous_price;
    double change_percentage;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
    {"Apple Inc.", 150.0, 145.0, 3.4},
    {"Microsoft Corp.", 220.0, 218.0, 1.0},
    {"Tesla Inc.", 110.0, 108.0, -2.0},
    {"Amazon Inc.", 200.0, 198.0, 1.6},
    {"Google Inc.", 175.0, 172.0, 1.7},
    {"Intel Corp.", 120.0, 118.0, 1.8},
    {"IBM Corp.", 105.0, 102.0, 3.0},
    {"Oracle Corp.", 90.0, 88.0, 2.2},
    {"Sony Corp.", 130.0, 128.0, 1.6},
    {"Samsung Electronics", 160.0, 158.0, 1.3}
};

void update_stock_prices()
{
    // Simulate random price changes
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].previous_price = stocks[i].current_price;
        stocks[i].current_price = rand() % 10 + 100.0;
        stocks[i].change_percentage = (stocks[i].current_price - stocks[i].previous_price) / stocks[i].previous_price * 100.0;
    }
}

int main()
{
    update_stock_prices();

    // Display stock information
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        printf("%s: %.2lf (%.2lf%%)\n", stocks[i].name, stocks[i].current_price, stocks[i].change_percentage);
    }

    return 0;
}