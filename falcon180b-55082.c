//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_DAYS 365

typedef struct {
    char name[30];
    double price;
} Stock;

void generateRandomPrices(Stock* stocks) {
    for(int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price = rand() % 1000;
    }
}

void printStockPrices(Stock* stocks) {
    for(int i = 0; i < MAX_STOCKS; i++) {
        printf("%s: %.2f\n", stocks[i].name, stocks[i].price);
    }
}

void simulateStockMarket(Stock* stocks, int days) {
    srand(time(NULL));
    for(int i = 0; i < days; i++) {
        for(int j = 0; j < MAX_STOCKS; j++) {
            stocks[j].price += rand() % 50 - 25;
        }
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    generateRandomPrices(stocks);
    int days;

    printf("Enter number of days to simulate: ");
    scanf("%d", &days);

    simulateStockMarket(stocks, days);

    printf("\nStock prices after %d days:\n", days);
    printStockPrices(stocks);

    return 0;
}