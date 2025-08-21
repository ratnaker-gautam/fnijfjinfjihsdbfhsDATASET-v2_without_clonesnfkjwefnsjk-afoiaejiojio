//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_NAME_LEN];
    double price;
} Stock;

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;
    char input[100];

    while (1) {
        printf("Enter a stock (name symbol price): ");
        fgets(input, sizeof(input), stdin);

        if (num_stocks >= MAX_STOCKS) {
            printf("Error: Too many stocks.\n");
            continue;
        }

        char *name = strtok(input, " ");
        char *symbol = strtok(NULL, " ");
        char *price_str = strtok(NULL, " ");

        if (name == NULL || symbol == NULL || price_str == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }

        strcpy(stocks[num_stocks].name, name);
        strcpy(stocks[num_stocks].symbol, symbol);
        stocks[num_stocks].price = atof(price_str);

        num_stocks++;
    }

    while (1) {
        printf("Enter a stock symbol to track: ");
        char symbol[MAX_NAME_LEN];
        fgets(symbol, sizeof(symbol), stdin);

        int index = -1;
        for (int i = 0; i < num_stocks; i++) {
            if (strcmp(stocks[i].symbol, symbol) == 0) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            printf("Error: Stock not found.\n");
            continue;
        }

        printf("Current price for %s: $%.2f\n", stocks[index].name, stocks[index].price);
    }

    return 0;
}