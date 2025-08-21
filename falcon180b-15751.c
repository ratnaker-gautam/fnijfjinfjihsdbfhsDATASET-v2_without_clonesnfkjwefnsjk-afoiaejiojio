//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
} stock_t;

int main() {
    int num_stocks = 0;
    stock_t stocks[MAX_STOCKS];

    FILE *fp = fopen("stocks.txt", "r");
    if (fp == NULL) {
        printf("Error: unable to open stocks file.\n");
        return 1;
    }

    char line[MAX_NAME_LEN + MAX_SYMBOL_LEN + MAX_PRICE_LEN + 2];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (num_stocks == MAX_STOCKS) {
            printf("Error: maximum number of stocks reached.\n");
            fclose(fp);
            return 1;
        }

        char *name = strtok(line, ",");
        char *symbol = strtok(NULL, ",");
        char *price_str = strtok(NULL, ",");

        if (name == NULL || symbol == NULL || price_str == NULL) {
            printf("Error: invalid stock data.\n");
            fclose(fp);
            return 1;
        }

        strcpy(stocks[num_stocks].name, name);
        strcpy(stocks[num_stocks].symbol, symbol);
        stocks[num_stocks].price = atof(price_str);

        num_stocks++;
    }

    fclose(fp);

    printf("Stock Market Tracker\n");
    printf("=====================\n");

    while (1) {
        system("clear");

        printf("Enter stock symbol to track: ");
        scanf("%s", stocks[0].symbol);

        for (int i = 0; i < num_stocks; i++) {
            if (strcmp(stocks[i].symbol, stocks[0].symbol) == 0) {
                printf("\nStock Name: %s\n", stocks[i].name);
                printf("Stock Symbol: %s\n", stocks[i].symbol);
                printf("Stock Price: $%.2f\n\n", stocks[i].price);
            }
        }

        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}