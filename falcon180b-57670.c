//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
} stock_t;

int main() {
    int num_stocks;
    char input[100];
    stock_t stocks[MAX_STOCKS];

    // Initialize stocks
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].symbol[0] = '\0';
        stocks[i].price = 0.0;
    }

    printf("Welcome to the Stock Market Tracker!\n");
    printf("How many stocks do you want to track? ");
    scanf("%d", &num_stocks);

    for (int i = 0; i < num_stocks; i++) {
        printf("Enter the name of stock %d: ", i+1);
        scanf("%s", stocks[i].name);

        printf("Enter the symbol of stock %d: ", i+1);
        scanf("%s", stocks[i].symbol);

        printf("Enter the current price of stock %s: ", stocks[i].symbol);
        scanf("%lf", &stocks[i].price);
    }

    while (1) {
        system("clear");
        printf("Stock Market Tracker\n");

        for (int i = 0; i < num_stocks; i++) {
            printf("%s (%s) - $%.2f\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
        }

        printf("\nEnter 'q' to quit or any other key to continue: ");
        scanf("%s", input);

        if (strcmp(input, "q") == 0) {
            break;
        }
    }

    return 0;
}