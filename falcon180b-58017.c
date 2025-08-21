//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
} stock;

int main() {
    stock stocks[MAX_STOCKS];
    int num_stocks = 0;
    char input[100];
    char *token;
    int i;

    // Initialize stocks with default values
    for (i = 0; i < MAX_STOCKS; i++) {
        strcpy(stocks[i].name, "");
        strcpy(stocks[i].symbol, "");
        stocks[i].price = 0.0;
    }

    // Read stocks from input file
    FILE *fp = fopen("stocks.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(input, 100, fp)!= NULL) {
        token = strtok(input, ",");
        strcpy(stocks[num_stocks].name, token);
        token = strtok(NULL, ",");
        strcpy(stocks[num_stocks].symbol, token);
        token = strtok(NULL, ",");
        stocks[num_stocks].price = atof(token);
        num_stocks++;
    }

    fclose(fp);

    // Print stocks
    printf("Name\tSymbol\tPrice\n");
    for (i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%.2f\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }

    return 0;
}