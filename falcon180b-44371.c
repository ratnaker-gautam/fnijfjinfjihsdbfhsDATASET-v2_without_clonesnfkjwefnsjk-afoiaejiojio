//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_DAYS 365

typedef struct {
    char name[20];
    double price;
    int day;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, double price, int day) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: too many stocks added.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].day = day;

    num_stocks++;
}

void calculate_returns(int num_days) {
    double returns[MAX_STOCKS];

    for (int i = 0; i < num_stocks; i++) {
        returns[i] = (stocks[i].price - stocks[i].price / pow(1.0 + 0.01, num_days)) * 100;
    }

    printf("Returns:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: %.2f%%\n", stocks[i].name, returns[i]);
    }
}

int main() {
    add_stock("AAPL", 100.0, 0);
    add_stock("GOOG", 500.0, 0);
    add_stock("MSFT", 75.0, 0);

    int num_days;

    printf("Enter number of days to track returns: ");
    scanf("%d", &num_days);

    calculate_returns(num_days);

    return 0;
}