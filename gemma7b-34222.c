//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_STOCK_NUMBER 10

typedef struct Stock
{
    char name[20];
    double current_price;
    double previous_price;
    double change;
} Stock;

Stock stocks[MAX_STOCK_NUMBER] = {
    {"Apple Inc.", 150.0, 148.0, 2.0},
    {"Microsoft Corp.", 240.0, 238.0, 2.0},
    {"Amazon Inc.", 160.0, 158.0, 2.0},
    {"Tesla Motors Inc.", 120.0, 118.0, 2.0},
    {"Google Inc.", 220.0, 218.0, 2.0}
};

int main()
{
    system("clear");

    // Display stock list
    printf("------------------------------------------------------------------------\n");
    printf("Stock List\n");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < MAX_STOCK_NUMBER; i++)
    {
        printf("%s (Current Price: %.2lf, Previous Price: %.2lf, Change: %.2lf)\n", stocks[i].name, stocks[i].current_price, stocks[i].previous_price, stocks[i].change);
    }

    // Sleep for 2 seconds
    sleep(2);

    // Update stock prices
    for (int i = 0; i < MAX_STOCK_NUMBER; i++)
    {
        stocks[i].previous_price = stocks[i].current_price;
        stocks[i].current_price = rand() % 10 + 100.0;
        stocks[i].change = stocks[i].current_price - stocks[i].previous_price;
    }

    // Display updated stock list
    printf("\n------------------------------------------------------------------------\n");
    printf("Updated Stock List\n");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < MAX_STOCK_NUMBER; i++)
    {
        printf("%s (Current Price: %.2lf, Previous Price: %.2lf, Change: %.2lf)\n", stocks[i].name, stocks[i].current_price, stocks[i].previous_price, stocks[i].change);
    }

    return 0;
}