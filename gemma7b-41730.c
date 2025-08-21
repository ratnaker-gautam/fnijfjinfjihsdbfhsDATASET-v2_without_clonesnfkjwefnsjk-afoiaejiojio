//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main()
{
    int i, j, k, n, m, arr[MAX], price[MAX], vol[MAX], time[MAX];
    char ch;

    // Initializing the Array
    for(i = 0; i < MAX; i++)
    {
        arr[i] = 0;
        price[i] = 0;
        vol[i] = 0;
        time[i] = 0;
    }

    // Getting the Number of Stocks
    printf("Enter the number of stocks you want to track: ");
    scanf("%d", &n);

    // Entering Stock Information
    for(i = 0; i < n; i++)
    {
        printf("Enter the name of the stock: ");
        scanf("%s", arr[i]);

        printf("Enter the initial price of the stock: ");
        scanf("%d", &price[i]);

        printf("Enter the volatility of the stock: ");
        scanf("%d", &vol[i]);

        printf("Enter the time of the transaction: ");
        scanf("%d", &time[i]);
    }

    // Calculating the Total Market Value
    m = 0;
    for(i = 0; i < n; i++)
    {
        m += price[i] * vol[i];
    }

    // Displaying the Stock Information
    printf("\nHere is your stock information:\n");
    for(i = 0; i < n; i++)
    {
        printf("Stock Name: %s\n", arr[i]);
        printf("Initial Price: %d\n", price[i]);
        printf("Volatility: %d\n", vol[i]);
        printf("Time of Transaction: %d\n", time[i]);
        printf("------------------------\n");
    }

    // Displaying the Total Market Value
    printf("\nTotal Market Value: %d\n", m);

    // Asking for further input
    printf("\nDo you want to continue tracking your stocks? (Y/N): ");
    scanf("%c", &ch);

    // Ending the program
    if(ch == 'Y')
    {
        main();
    }

    return 0;
}