//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <ctype.h>

// Declare global variables
int stockPrice = 0;
int stockQuantity = 0;
char stockSymbol[10];
char stockName[20];

void printStockInfo(void) {
    printf("Stock Name: %s\n", stockName);
    printf("Stock Symbol: %s\n", stockSymbol);
    printf("Stock Price: %.2f\n", stockPrice);
    printf("Stock Quantity: %d\n", stockQuantity);
}

int main(void) {
    // Initialize global variables
    stockPrice = 0;
    stockQuantity = 0;

    // Generate random stock name and symbol
    srand(time(NULL));
    for (int i = 0; i < sizeof(stockName); i++) {
        stockName[i] = 'A' + rand() % 26;
    }
    for (int i = 0; i < sizeof(stockSymbol); i++) {
        stockSymbol[i] = '0' + rand() % 10;
    }

    // Print stock information
    printf("Stock Name: %s\n", stockName);
    printf("Stock Symbol: %s\n", stockSymbol);
    printf("Stock Price: %.2f\n", stockPrice);
    printf("Stock Quantity: %d\n", stockQuantity);

    // Simulate stock price change
    int changeAmount = rand() % 5;
    if (changeAmount == 0) {
        stockPrice += 0.01;
        printf("Stock price increased by 1%!\n");
    } else if (changeAmount == 1) {
        stockPrice += 0.02;
        printf("Stock price increased by 2%!\n");
    } else if (changeAmount == 2) {
        stockPrice -= 0.02;
        printf("Stock price decreased by 2%!\n");
    } else if (changeAmount == 3) {
        stockPrice -= 0.01;
        printf("Stock price decreased by 1%!\n");
    }

    // Print updated stock information
    printf("Updated Stock Name: %s\n", stockName);
    printf("Updated Stock Symbol: %s\n", stockSymbol);
    printf("Updated Stock Price: %.2f\n", stockPrice);
    printf("Updated Stock Quantity: %d\n", stockQuantity);

    // Repeat process for 10 cycles
    for (int i = 0; i < 10; i++) {
        printStockInfo();
        int changeAmount = rand() % 5;
        if (changeAmount == 0) {
            stockPrice += 0.01;
            printf("Stock price increased by 1%!\n");
        } else if (changeAmount == 1) {
            stockPrice += 0.02;
            printf("Stock price increased by 2%!\n");
        } else if (changeAmount == 2) {
            stockPrice -= 0.02;
            printf("Stock price decreased by 2%!\n");
        } else if (changeAmount == 3) {
            stockPrice -= 0.01;
            printf("Stock price decreased by 1%!\n");
        }
    }

    return 0;
}