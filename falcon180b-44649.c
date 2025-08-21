//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 20
#define MAX_SYMBOLS 10
#define MAX_PRICE 1000

typedef struct {
    char symbol[MAX_SYMBOLS];
    int price;
} stock;

int main() {
    int i, j, numStocks;
    stock stocks[MAX_STOCKS];
    char input[100];

    // Initialize stocks
    for (i = 0; i < MAX_STOCKS; i++) {
        stocks[i].symbol[0] = '\0';
        stocks[i].price = 0;
    }

    // Get number of stocks
    printf("Enter the number of stocks to track: ");
    scanf("%d", &numStocks);

    // Get stock symbols and prices
    printf("Enter stock symbols and prices (symbol price):\n");
    for (i = 0; i < numStocks; i++) {
        scanf("%s %d", stocks[i].symbol, &stocks[i].price);
    }

    // Track stocks
    printf("\nStock Market Tracker\n");
    printf("------------------------------------\n");
    printf("Symbol\tPrice\n");
    printf("------------------------------------\n");
    for (i = 0; i < numStocks; i++) {
        printf("%-10s\t%d\n", stocks[i].symbol, stocks[i].price);
    }

    // Allow user to add or remove stocks
    while (1) {
        printf("\nEnter 'a' to add a stock or 'r' to remove a stock: ");
        scanf(" %c", &input[0]);

        if (toupper(input[0]) == 'A') {
            printf("Enter stock symbol and price (symbol price): ");
            scanf("%s %d", stocks[numStocks].symbol, &stocks[numStocks].price);
            numStocks++;
            printf("\nStock added.\n");
        } else if (toupper(input[0]) == 'R') {
            printf("Enter stock symbol to remove: ");
            scanf("%s", input);

            for (i = 0; i < numStocks; i++) {
                if (strcmp(stocks[i].symbol, input) == 0) {
                    for (j = i; j < numStocks - 1; j++) {
                        strcpy(stocks[j].symbol, stocks[j + 1].symbol);
                        stocks[j].price = stocks[j + 1].price;
                    }
                    numStocks--;
                    printf("\nStock removed.\n");
                    break;
                }
            }
        } else {
            printf("\nInvalid input. Try again.\n");
        }
    }

    return 0;
}