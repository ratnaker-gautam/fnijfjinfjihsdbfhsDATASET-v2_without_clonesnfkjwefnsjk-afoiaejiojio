//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int quantity;
} stock_t;

int main() {
    int num_stocks = 0;
    stock_t stocks[MAX_STOCKS];

    // Initialize stocks array with default values
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].symbol[0] = '\0';
        stocks[i].price = 0.0;
        stocks[i].quantity = 0;
    }

    // Read stocks data from file
    FILE *fp = fopen("stocks.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (num_stocks >= MAX_STOCKS) {
            printf("Error: Maximum number of stocks reached.\n");
            exit(1);
        }

        char *token = strtok(line, ",");
        strcpy(stocks[num_stocks].name, token);

        token = strtok(NULL, ",");
        strcpy(stocks[num_stocks].symbol, token);

        token = strtok(NULL, ",");
        stocks[num_stocks].price = atof(token);

        token = strtok(NULL, ",");
        stocks[num_stocks].quantity = atoi(token);

        num_stocks++;
    }

    fclose(fp);

    // Sort stocks by price
    for (int i = 0; i < num_stocks - 1; i++) {
        for (int j = i + 1; j < num_stocks; j++) {
            if (stocks[i].price > stocks[j].price) {
                stock_t temp = stocks[i];
                stocks[i] = stocks[j];
                stocks[j] = temp;
            }
        }
    }

    // Print stocks table
    printf("+-----------------+---------------+--------+\n");
    printf("| Name            | Symbol        | Price  |\n");
    printf("+-----------------+---------------+--------+\n");

    for (int i = 0; i < num_stocks; i++) {
        printf("| %-20s | %-10s | $%.2f |\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }

    return 0;
}