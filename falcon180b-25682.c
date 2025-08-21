//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 10
#define MAX_SYMBOL_LENGTH 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    float price;
    int quantity;
} stock;

void init_stock(stock* s) {
    strcpy(s->name, "");
    strcpy(s->symbol, "");
    s->price = 0;
    s->quantity = 0;
}

int main() {
    stock stocks[MAX_STOCKS];
    int num_stocks = 0;
    char input[100];

    init_stock(&stocks[0]);

    while (1) {
        printf("Enter a stock (name symbol price quantity): ");
        fgets(input, sizeof(input), stdin);

        if (strlen(input) == 0) {
            break;
        }

        int i;
        for (i = 0; i < num_stocks; i++) {
            if (strcmp(stocks[i].symbol, input) == 0) {
                printf("Stock already exists.\n");
                break;
            }
        }

        if (i == num_stocks) {
            num_stocks++;
            init_stock(&stocks[num_stocks - 1]);
            strcpy(stocks[num_stocks - 1].symbol, input);

            printf("Enter stock name: ");
            fgets(input, sizeof(input), stdin);
            strcpy(stocks[num_stocks - 1].name, input);

            printf("Enter stock price: ");
            fgets(input, sizeof(input), stdin);
            stocks[num_stocks - 1].price = atof(input);

            printf("Enter stock quantity: ");
            fgets(input, sizeof(input), stdin);
            stocks[num_stocks - 1].quantity = atoi(input);
        }
    }

    printf("Stocks:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s (%s) - $%.2f - %d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
    }

    return 0;
}