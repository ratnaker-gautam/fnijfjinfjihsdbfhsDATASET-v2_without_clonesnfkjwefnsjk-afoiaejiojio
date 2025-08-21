//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    char side = 'B';
    char direction = 'U';
    int shares = 100;
    double price = 100.0;

    printf("**Trading Floor - Romeo and Juliet Edition**\n\n");

    while (1)
    {
        // Market Update
        double new_price = rand() % 10 + 100.0;
        int new_shares = rand() % 100 + 100;

        // Check if the market is moving in our favor
        if (new_price > price && direction == 'U')
        {
            printf("Buy! Buy! Buy! Price: %.2lf, Shares: %d\n", new_price, new_shares);
            shares += new_shares;
            price = new_price;
        }
        else if (new_price < price && direction == 'D')
        {
            printf("Sell! Sell! Sell! Price: %.2lf, Shares: %d\n", new_price, new_shares);
            shares -= new_shares;
            price = new_price;
        }

        // Check if we need to switch sides
        if (shares > 100)
        {
            side = 'S';
            direction = 'D';
            printf("Switching sides to Sell... Side: %c, Direction: %c, Shares: %d\n", side, direction, shares);
        }
        else if (shares < 100)
        {
            side = 'B';
            direction = 'U';
            printf("Switching sides to Buy... Side: %c, Direction: %c, Shares: %d\n", side, direction, shares);
        }

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}