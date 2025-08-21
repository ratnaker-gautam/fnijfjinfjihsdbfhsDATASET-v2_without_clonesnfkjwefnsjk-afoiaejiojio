//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];
} Stock;

bool isNumber(char c) {
    return isdigit(c) || c == '.';
}

int main() {
    FILE *fp = fopen("stocks.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open stocks file.\n");
        return 1;
    }

    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (numStocks >= MAX_STOCKS) {
            printf("Error: too many stocks in file.\n");
            fclose(fp);
            return 2;
        }

        char *name = strtok(line, ",");
        if (name == NULL) {
            printf("Error: missing name in stock data.\n");
            fclose(fp);
            return 3;
        }

        strcpy(stocks[numStocks].name, name);

        char *symbol = strtok(NULL, ",");
        if (symbol == NULL) {
            printf("Error: missing symbol in stock data.\n");
            fclose(fp);
            return 4;
        }

        strcpy(stocks[numStocks].symbol, symbol);

        char *priceStr = strtok(NULL, ",");
        if (priceStr == NULL) {
            printf("Error: missing price in stock data.\n");
            fclose(fp);
            return 5;
        }

        int i = 0;
        while (priceStr[i]!= '\0') {
            if (!isNumber(priceStr[i])) {
                printf("Error: invalid price format in stock data.\n");
                fclose(fp);
                return 6;
            }
            i++;
        }

        strcpy(stocks[numStocks].price, priceStr);

        numStocks++;
    }

    fclose(fp);

    printf("Number of stocks: %d\n", numStocks);

    for (int i = 0; i < numStocks; i++) {
        printf("Name: %s\nSymbol: %s\nPrice: %s\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }

    return 0;
}