//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCK_NUM 10
#define UPDATE_INTERVAL 5 // in seconds

int main()
{
    int i, j, stock_num = 0, update_count = 0;
    double stock_price[MAX_STOCK_NUM], rand_change, change, total_change = 0;
    char stock_name[MAX_STOCK_NUM][20];

    // Initialize stock data
    for (i = 0; i < MAX_STOCK_NUM; i++)
    {
        stock_name[i][0] = '\0';
        stock_price[i] = 0.0;
    }

    // Generate stock names
    for (i = 0; i < MAX_STOCK_NUM; i++)
    {
        sprintf(stock_name[i], "Stock %d", i + 1);
    }

    // Simulate stock price updates
    while (update_count < 10)
    {
        // Calculate random change
        rand_change = (double)rand() / RAND_MAX;
        change = rand_change * 0.05;

        // Update stock prices
        for (i = 0; i < MAX_STOCK_NUM; i++)
        {
            stock_price[i] += change;
        }

        // Calculate total change
        total_change = 0.0;
        for (i = 0; i < MAX_STOCK_NUM; i++)
        {
            total_change += stock_price[i] - stock_price[i] * update_count / UPDATE_INTERVAL;
        }

        // Print stock prices
        printf("Stock Prices:\n");
        for (i = 0; i < MAX_STOCK_NUM; i++)
        {
            printf("%s: %.2lf\n", stock_name[i], stock_price[i]);
        }

        // Print total change
        printf("Total Change: %.2lf\n", total_change);

        // Increment update count
        update_count++;

        // Sleep for update interval
        sleep(UPDATE_INTERVAL);
    }

    return 0;
}