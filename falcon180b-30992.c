//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_STOCKS 100
#define MAX_HISTORY 1000

typedef struct {
    char symbol[10];
    double price;
    time_t timestamp;
} Stock;

typedef struct {
    Stock history[MAX_HISTORY];
    int index;
} StockHistory;

void init_history(StockHistory *history) {
    history->index = 0;
    memset(history->history, 0, sizeof(Stock) * MAX_HISTORY);
}

void add_stock(StockHistory *history, char *symbol, double price, time_t timestamp) {
    history->history[history->index].symbol[0] = '\0';
    strncat(history->history[history->index].symbol, symbol, sizeof(history->history[history->index].symbol) - 1);
    history->history[history->index].price = price;
    history->history[history->index].timestamp = timestamp;
    history->index++;
}

void print_history(StockHistory *history) {
    printf("Stock History:\n");
    for (int i = 0; i < history->index; i++) {
        printf("%s %.2f %s\n", history->history[i].symbol, history->history[i].price, ctime(&history->history[i].timestamp));
    }
}

void update_stock(Stock *stock, char *symbol, double price, time_t timestamp) {
    strcpy(stock->symbol, symbol);
    stock->price = price;
    stock->timestamp = timestamp;
}

int main() {
    StockHistory history;
    init_history(&history);

    char symbol[10];
    double price;
    time_t timestamp;

    printf("Enter the stock symbol: ");
    scanf("%s", symbol);

    while (true) {
        printf("Enter the stock price: ");
        scanf("%lf", &price);

        if (price < 0) {
            printf("Invalid price.\n");
            continue;
        }

        gettimeofday(&timestamp, NULL);

        add_stock(&history, symbol, price, timestamp);

        printf("Stock added to history.\n");

        if (history.index >= MAX_HISTORY) {
            printf("History limit reached. Exiting program.\n");
            break;
        }
    }

    print_history(&history);

    return 0;
}