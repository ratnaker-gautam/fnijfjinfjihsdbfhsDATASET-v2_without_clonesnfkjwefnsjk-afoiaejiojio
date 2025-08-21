//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STOCK_NUM 10
#define MAX_STOCK_NAME_LEN 20

typedef struct Stock
{
    char name[MAX_STOCK_NAME_LEN];
    double currentPrice;
    double previousPrice;
    double change;
    double volatility;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
    {"Apple Inc. (AAPL)", 146.23, 148.01, -1.78, 1.2},
    {"Microsoft Corp. (MSFT)", 254.12, 255.00, -0.88, 0.7},
    {"Tesla Inc. (TSLA)", 923.45, 922.00, 1.45, 2.1},
    {"Amazon.com Inc. (AMZN)", 3122.13, 3120.00, 2.13, 1.9},
    {"Alphabet Inc. (GOOGL)", 2345.21, 2343.00, 2.21, 1.6},
    {"Intel Corp. (INTC)", 102.34, 103.00, -0.66, 0.8},
    {"Sony Corp. (SNE)", 218.56, 219.00, -0.44, 1.1},
    {"Honda Motor Co. (HND) ", 202.12, 202.00, 0.12, 0.6},
    {"Toyota Motor Corp. (TM)", 187.34, 188.00, -0.66, 0.9},
    {"Ford Motor Company (F) ", 12.43, 12.00, 0.43, 1.8}
};

int main()
{
    // Market Simulation
    srand(time(NULL));

    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].previousPrice = stocks[i].currentPrice + (rand() % 5) / 10.0;
        stocks[i].change = (rand() % 3) / 10.0 - (rand() % 3) / 10.0;
        stocks[i].volatility = (rand() % 5) / 10.0;
    }

    // Print Stock Information
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        printf("%s: $%.2lf, Change: %.2lf, Volatility: %.2lf\n", stocks[i].name, stocks[i].currentPrice, stocks[i].change, stocks[i].volatility);
    }

    return 0;
}