//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCK_NUMBER 10
#define MAX_STOCK_NAME_LENGTH 20

typedef struct Stock
{
    char name[MAX_STOCK_NAME_LENGTH];
    int current_price;
    int previous_price;
    double change_percentage;
} Stock;

Stock stocks[MAX_STOCK_NUMBER] = {
    {"Apple Inc.", 140, 135, 3.0},
    {"Microsoft Corp.", 220, 210, 4.0},
    {"Amazon Inc.", 280, 270, 2.0},
    {"Tesla Inc.", 350, 340, 2.5},
    {"Google Inc.", 240, 230, 4.5},
    {"Facebook Inc.", 260, 250, 2.0},
    {"Intel Inc.", 180, 170, 5.0},
    {"IBM Corp.", 160, 150, 4.0},
    {"Oracle Corp.", 200, 190, 3.0},
    {"Cisco Systems Inc.", 120, 110, 4.0}
};

void update_stock_prices()
{
    for (int i = 0; i < MAX_STOCK_NUMBER; i++)
    {
        stocks[i].previous_price = stocks[i].current_price;
        stocks[i].current_price = rand() % 100 + 100;
        stocks[i].change_percentage = (double)(stocks[i].current_price - stocks[i].previous_price) / stocks[i].previous_price * 100.0;
    }
}

void display_stock_list()
{
    printf("--------------------------------------------------------\n");
    printf("Stock List\n");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < MAX_STOCK_NUMBER; i++)
    {
        printf("%-20s: $%d, %d, %f%%\n", stocks[i].name, stocks[i].current_price, stocks[i].previous_price, stocks[i].change_percentage);
    }
    printf("--------------------------------------------------------\n");
}

int main()
{
    update_stock_prices();
    display_stock_list();

    return 0;
}