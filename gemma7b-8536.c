//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main()
{
    int i, j, k, l, n, m;
    char ch, cmd;
    double p, q, r, avg, total, min, max, current, prev, diff;

    // Market data
    double stock_price[MAX] = {0.0};
    int stock_quantity[MAX] = {0};

    // Initialize the market
    for (i = 0; i < MAX; i++)
    {
        stock_price[i] = rand() % 1000;
        stock_quantity[i] = rand() % 100;
    }

    // User interface
    printf("Welcome to the Stock Market Simulator!\n");
    printf("Please select an option:**\n");
    printf("1. View Stock Prices\n");
    printf("2. Buy Stock\n");
    printf("3. Sell Stock\n");
    printf("4. Calculate Average Price\n");
    printf("5. Find Minimum and Maximum Prices\n");
    printf("6. Exit\n");

    scanf(" %c", &cmd);

    switch (cmd)
    {
        case '1':
            for (i = 0; i < MAX; i++)
            {
                printf("Stock Name: %d, Price: %.2lf, Quantity: %d\n", i, stock_price[i], stock_quantity[i]);
            }
            break;

        case '2':
            printf("Enter the stock index: ");
            scanf(" %d", &n);
            printf("Enter the number of shares you want to buy: ");
            scanf(" %d", &m);
            if (m <= stock_quantity[n])
            {
                stock_quantity[n] -= m;
                total = m * stock_price[n];
                printf("Total cost: %.2lf\n", total);
            }
            else
            {
                printf("Error: insufficient quantity.\n");
            }
            break;

        case '3':
            printf("Enter the stock index: ");
            scanf(" %d", &n);
            printf("Enter the number of shares you want to sell: ");
            scanf(" %d", &m);
            if (m <= stock_quantity[n])
            {
                stock_quantity[n] += m;
                total = m * stock_price[n];
                printf("Total revenue: %.2lf\n", total);
            }
            else
            {
                printf("Error: insufficient quantity.\n");
            }
            break;

        case '4':
            avg = 0.0;
            for (i = 0; i < MAX; i++)
            {
                avg += stock_price[i] * stock_quantity[i];
            }
            avg /= total;
            printf("Average Price: %.2lf\n", avg);
            break;

        case '5':
            min = stock_price[0];
            max = stock_price[0];
            for (i = 0; i < MAX; i++)
            {
                if (stock_price[i] < min)
                {
                    min = stock_price[i];
                }
                if (stock_price[i] > max)
                {
                    max = stock_price[i];
                }
            }
            printf("Minimum Price: %.2lf\n", min);
            printf("Maximum Price: %.2lf\n", max);
            break;

        case '6':
            exit(0);
            break;

        default:
            printf("Invalid command.\n");
            break;
    }

    return 0;
}