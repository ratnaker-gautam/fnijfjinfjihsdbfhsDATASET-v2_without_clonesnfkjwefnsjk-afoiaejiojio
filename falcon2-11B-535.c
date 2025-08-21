//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: inquisitive
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

int main()
{
    srand(time(0));
    char stock[10][20] = {"AAPL", "GOOG", "FB", "AMZN", "MSFT", "TSLA", "NVDA", "AMD", "INTC", "ORCL"};
    char symbol[20];
    int i;
    int price[10];
    int price_change[10];
    int max_gain = 0;
    int max_loss = 0;
    int day_count = 0;

    printf("Welcome to the Stock Market Tracker!\n");

    for(i = 0; i < 10; i++)
    {
        price[i] = rand() % 100 + 1;
        printf("Stock: %s, Price: $%.2f\n", stock[i], price[i]);
    }

    printf("Initial Prices:\n");
    for(i = 0; i < 10; i++)
    {
        printf("%s: $%.2f\n", stock[i], price[i]);
    }

    while(1)
    {
        printf("\nToday's prices:\n");
        for(i = 0; i < 10; i++)
        {
            price_change[i] = (rand() % 2 == 0? -1 : 1) * (price[i] - rand() % 20 + 1);
            price[i] += price_change[i];
            printf("%s: $%.2f (+%d)\n", stock[i], price[i], price_change[i]);
        }

        if(price[0] > price[1] && price[1] > price[2] && price[2] > price[3] && price[3] > price[4] && price[4] > price[5] && price[5] > price[6] && price[6] > price[7] && price[7] > price[8] && price[8] > price[9])
        {
            printf("AAPL is the winner! \n");
            printf("AAPL: $%.2f\n", price[0]);
        }
        else if(price[0] < price[1] && price[1] < price[2] && price[2] < price[3] && price[3] < price[4] && price[4] < price[5] && price[5] < price[6] && price[6] < price[7] && price[7] < price[8] && price[8] < price[9])
        {
            printf("GOOG is the winner! \n");
            printf("GOOG: $%.2f\n", price[1]);
        }
        else if(price[0] < price[1] && price[1] < price[2] && price[2] < price[3] && price[3] < price[4] && price[4] < price[5] && price[5] < price[6] && price[6] < price[7] && price[7] < price[8] && price[8] < price[9])
        {
            printf("FB is the winner! \n");
            printf("FB: $%.2f\n", price[2]);
        }
        else if(price[0] < price[1] && price[1] < price[2] && price[2] < price[3] && price[3] < price[4] && price[4] < price[5] && price[5] < price[6] && price[6] < price[7] && price[7] < price[8] && price[8] < price[9])
        {
            printf("AMZN is the winner! \n");
            printf("AMZN: $%.2f\n", price[3]);
        }
        else if(price[0] < price[1] && price[1] < price[2] && price[2] < price[3] && price[3] < price[4] && price[4] < price[5] && price[5] < price[6] && price[6] < price[7] && price[7] < price[8] && price[8] < price[9])
        {
            printf("MSFT is the winner! \n");
            printf("MSFT: $%.2f\n", price[4]);
        }
        else if(price[0] < price[1] && price[1] < price[2] && price[2] < price[3] && price[3] < price[4] && price[4] < price[5] && price[5] < price[6] && price[6] < price[7] && price[7] < price[8] && price[8] < price[9])
        {
            printf("TSLA is the winner! \n");
            printf("TSLA: $%.2f\n", price[5]);
        }
        else if(price[0] < price[1] && price[1] < price[2] && price[2] < price[3] && price[3] < price[4] && price[4] < price[5] && price[5] < price[6] && price[6] < price[7] && price[7] < price[8] && price[8] < price[9])
        {
            printf("NVDA is the winner! \n");
            printf("NVDA: $%.2f\n", price[6]);
        }
        else if(price[0] < price[1] && price[1] < price[2] && price[2] < price[3] && price[3] < price[4] && price[4] < price[5] && price[5] < price[6] && price[6] < price[7] && price[7] < price[8] && price[8] < price[9])
        {
            printf("AMD is the winner! \n");
            printf("AMD: $%.2f\n", price[7]);
        }
        else if(price[0] < price[1] && price[1] < price[2] && price[2] < price[3] && price[3] < price[4] && price[4] < price[5] && price[5] < price[6] && price[6] < price[7] && price[7] < price[8] && price[8] < price[9])
        {
            printf("INTC is the winner! \n");
            printf("INTC: $%.2f\n", price[8]);
        }
        else if(price[0] < price[1] && price[1] < price[2] && price[2] < price[3] && price[3] < price[4] && price[4] < price[5] && price[5] < price[6] && price[6] < price[7] && price[7] < price[8] && price[8] < price[9])
        {
            printf("ORCL is the winner! \n");
            printf("ORCL: $%.2f\n", price[9]);
        }
        else
        {
            printf("All stocks are tied! \n");
        }

        printf("\n");

        printf("Day %d \n", ++day_count);

        for(i = 0; i < 10; i++)
        {
            if(price[i] > max_gain)
            {
                max_gain = price[i];
            }

            if(price[i] < max_loss)
            {
                max_loss = price[i];
            }
        }

        printf("Max Gain: $%.2f \n", max_gain);
        printf("Max Loss: $%.2f \n", max_loss);
    }

    return 0;
}