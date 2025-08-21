//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    double change;
} Stock;

void print_stocks(Stock *stocks, int num_stocks) {
    printf("Stock Market Tracker\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f (%.2f%%)\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
}

void update_stocks(Stock *stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        double new_price = (rand() % 10000) / 100.0;
        stocks[i].price = new_price;
        stocks[i].change = (new_price - stocks[i].price) / stocks[i].price * 100.0;
    }
}

int main() {
    Stock stocks[MAX_STOCKS] = {
        {"Apple", 123.45, 0.0},
        {"Google", 234.56, 0.0},
        {"Microsoft", 345.67, 0.0},
        {"Amazon", 456.78, 0.0},
        {"Facebook", 567.89, 0.0},
        {"Alphabet", 678.90, 0.0},
        {"Netflix", 789.01, 0.0},
        {"Twitter", 890.12, 0.0},
        {"Tesla", 901.23, 0.0},
        {"Spotify", 101.23, 0.0},
    };

    int num_stocks = sizeof(stocks) / sizeof(stocks[0]);

    print_stocks(stocks, num_stocks);

    for (int i = 0; i < 10; i++) {
        update_stocks(stocks, num_stocks);
        print_stocks(stocks, num_stocks);
        sleep(1);
    }

    return 0;
}