//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_HISTORY 1000

typedef struct {
    char symbol[10];
    double price;
    int volume;
    time_t timestamp;
} Stock;

typedef struct {
    Stock history[MAX_HISTORY];
    int current_index;
} StockHistory;

void init_stock_history(StockHistory* history) {
    history->current_index = 0;
    for (int i = 0; i < MAX_HISTORY; i++) {
        history->history[i].symbol[0] = '\0';
        history->history[i].price = 0.0;
        history->history[i].volume = 0;
        history->history[i].timestamp = 0;
    }
}

void add_stock_data(StockHistory* history, char* symbol, double price, int volume) {
    if (history->current_index >= MAX_HISTORY) {
        history->current_index = 0;
    }
    strcpy(history->history[history->current_index].symbol, symbol);
    history->history[history->current_index].price = price;
    history->history[history->current_index].volume = volume;
    history->history[history->current_index].timestamp = time(NULL);
    history->current_index++;
}

void print_stock_history(StockHistory* history) {
    printf("Stock History:\n");
    printf("=================\n");
    printf("Symbol\tPrice\tVolume\tTimestamp\n");
    for (int i = 0; i < MAX_HISTORY; i++) {
        if (history->history[i].symbol[0]!= '\0') {
            printf("%s\t%.2f\t%d\t%s\n", history->history[i].symbol, history->history[i].price, history->history[i].volume, ctime(&history->history[i].timestamp));
        }
    }
}

int main() {
    StockHistory history;
    init_stock_history(&history);

    char symbol[10];
    double price;
    int volume;

    while (1) {
        printf("Enter stock symbol: ");
        scanf("%s", symbol);

        if (strcasecmp(symbol, "exit") == 0) {
            break;
        }

        printf("Enter stock price: ");
        scanf("%lf", &price);

        printf("Enter stock volume: ");
        scanf("%d", &volume);

        add_stock_data(&history, symbol, price, volume);
    }

    print_stock_history(&history);

    return 0;
}