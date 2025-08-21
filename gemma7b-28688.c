//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCK_NUM 10

typedef struct Stock
{
    char name[20];
    int current_price;
    int previous_price;
    double change_percentage;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
    {"Apple Inc.", 150, 145, 2.6},
    {"Microsoft Corp.", 200, 198, 0.7},
    {"Amazon Inc.", 120, 118, 1.7},
    {"Tesla Motors Inc.", 220, 215, 1.1},
    {"Google Inc.", 180, 175, 2.8},
    {"Ford Motor Company", 130, 128, 0.8},
    {"General Motors Inc.", 110, 108, 1.8},
    {"Volkswagen AG", 170, 165, 2.2},
    {"Honda Motor Company", 160, 155, 1.6},
    {"Nissan Motor Company", 140, 135, 1.1}
};

void calculate_stock_changes()
{
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].change_percentage = (double) (stocks[i].current_price - stocks[i].previous_price) / stocks[i].previous_price * 100;
    }
}

void print_stock_changes()
{
    printf("----------------------------------------\n");
    printf("Stock Changes:\n");
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        printf("%s: %.2f%% (%d)\n", stocks[i].name, stocks[i].change_percentage, stocks[i].current_price);
    }
    printf("----------------------------------------\n");
}

int main()
{
    calculate_stock_changes();
    print_stock_changes();

    return 0;
}