//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float current_price;
    float previous_price;
} Stock;

void initialize_stocks(Stock stocks[], int *stock_count) {
    strcpy(stocks[(*stock_count)++].name, "AAPL");
    stocks[*stock_count - 1].current_price = 150.0;
    stocks[*stock_count - 1].previous_price = stocks[*stock_count - 1].current_price;

    strcpy(stocks[(*stock_count)++].name, "GOOGL");
    stocks[*stock_count - 1].current_price = 2800.0;
    stocks[*stock_count - 1].previous_price = stocks[*stock_count - 1].current_price;

    strcpy(stocks[(*stock_count)++].name, "AMZN");
    stocks[*stock_count - 1].current_price = 3400.0;
    stocks[*stock_count - 1].previous_price = stocks[*stock_count - 1].current_price;

    strcpy(stocks[(*stock_count)++].name, "TSLA");
    stocks[*stock_count - 1].current_price = 700.0;
    stocks[*stock_count - 1].previous_price = stocks[*stock_count - 1].current_price;
}

void update_stock_prices(Stock stocks[], int stock_count) {
    srand(time(NULL));
    for (int i = 0; i < stock_count; i++) {
        stocks[i].previous_price = stocks[i].current_price; // Save the current price before updating
        stocks[i].current_price += (rand() % 21 - 10) * 0.1; // Random fluctuation between -1.0 and +1.0
    }
}

void print_price_change(Stock stock) {
    float change = stock.current_price - stock.previous_price;
    printf("%s: Current Price: %.2f, Change: %.2f\n",
           stock.name,
           stock.current_price,
           change);
}

int main() {
    Stock stocks[MAX_STOCKS];
    int stock_count = 0;

    printf("Elementary, my dear Watson! A Stock Market Tracker has commenced.\n");
    initialize_stocks(stocks, &stock_count);

    while (1) {
        printf("\nUpdating stock prices...\n");
        update_stock_prices(stocks, stock_count);

        printf("Here are the latest stock prices and changes:\n");
        for (int i = 0; i < stock_count; i++) {
            print_price_change(stocks[i]);
        }

        char command[10];
        printf("\nEnter 'exit' to quit or any key to refresh: ");
        fgets(command, sizeof(command), stdin);
        if (strncmp(command, "exit", 4) == 0) {
            printf("Closing the stock market tracker. Remember, always be wary of investment advice!\n");
            break;
        }
    }

    return 0;
}