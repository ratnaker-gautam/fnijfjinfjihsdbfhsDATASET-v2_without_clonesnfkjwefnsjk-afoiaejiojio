//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_STOCKS 100

typedef struct {
    char name[20];
    double price;
    double change;
} stock;

void update_stocks(stock *stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        stocks[i].price += stocks[i].change;
    }
}

void print_stocks(stock *stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f (+/-$%.2f)\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
}

int main() {
    stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (num_stocks >= MAX_STOCKS) {
            printf("Error: Too many stocks.\n");
            break;
        }

        if (sscanf(input, "%s $%.2f (+/-$%.2f)", stocks[num_stocks].name, &stocks[num_stocks].price, &stocks[num_stocks].change)!= 3) {
            printf("Error: Invalid input.\n");
            continue;
        }

        num_stocks++;
    }

    while (1) {
        update_stocks(stocks, num_stocks);
        print_stocks(stocks, num_stocks);
        sleep(5);
    }

    return 0;
}