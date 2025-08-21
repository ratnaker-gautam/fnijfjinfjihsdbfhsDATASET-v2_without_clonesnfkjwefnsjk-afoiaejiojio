//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCK_NUM 10

typedef struct Stock {
    char name[20];
    double current_price;
    double previous_price;
    double change;
    int quantity;
} Stock;

void update_stock(Stock *stock) {
    printf("Enter the current price of %s:", stock->name);
    scanf("%lf", &stock->current_price);

    stock->change = (stock->current_price - stock->previous_price) / stock->previous_price * 100;

    if (stock->change > 0) {
        printf("%s is up %.2f%%.\n", stock->name, stock->change);
    } else if (stock->change < 0) {
        printf("%s is down %.2f%%.\n", stock->name, -stock->change);
    } else {
        printf("%s is unchanged.\n", stock->name);
    }

    stock->previous_price = stock->current_price;
}

int main() {
    Stock stocks[MAX_STOCK_NUM];

    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].current_price = 0.0;
        stocks[i].previous_price = 0.0;
        stocks[i].change = 0.0;
        stocks[i].quantity = 0;
    }

    printf("Welcome to the stock market tracker!\n");

    while (1) {
        printf("Enter the name of the stock you want to update:");
        char stock_name[20];
        scanf("%s", stock_name);

        int found = 0;
        for (int i = 0; i < MAX_STOCK_NUM; i++) {
            if (strcmp(stocks[i].name, stock_name) == 0) {
                found = 1;
                update_stock(&stocks[i]);
            }
        }

        if (!found) {
            printf("Stock not found.\n");
        }

        printf("Would you like to continue? (Y/N): ");
        char answer;
        scanf(" %c", &answer);

        if (answer == 'N') {
            break;
        }
    }

    printf("Thank you for using the stock market tracker!\n");

    return 0;
}