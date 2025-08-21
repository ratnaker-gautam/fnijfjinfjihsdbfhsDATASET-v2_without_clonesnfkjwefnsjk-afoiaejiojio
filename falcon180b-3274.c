//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_STOCKS 50
#define MAX_HISTORY 100

typedef struct {
    char symbol[10];
    double price;
    int volume;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int num_stocks;
    time_t last_update;
} StockTracker;

void init_stock_tracker(StockTracker* tracker) {
    tracker->num_stocks = 0;
    tracker->last_update = 0;
}

void add_stock(StockTracker* tracker, char* symbol, double price, int volume) {
    if (tracker->num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(tracker->stocks[tracker->num_stocks].symbol, symbol);
    tracker->stocks[tracker->num_stocks].price = price;
    tracker->stocks[tracker->num_stocks].volume = volume;
    tracker->num_stocks++;
}

void print_stocks(StockTracker* tracker) {
    printf("Current stocks:\n");
    for (int i = 0; i < tracker->num_stocks; i++) {
        printf("%s %.2f %d\n", tracker->stocks[i].symbol, tracker->stocks[i].price, tracker->stocks[i].volume);
    }
}

void update_stock_prices(StockTracker* tracker) {
    time_t curr_time = time(NULL);
    if (curr_time - tracker->last_update >= 60) { // Update prices every minute
        tracker->last_update = curr_time;

        for (int i = 0; i < tracker->num_stocks; i++) {
            double new_price = tracker->stocks[i].price * (1 + (rand() % 101 - 50) / 100.0);
            tracker->stocks[i].price = new_price;
        }
    }
}

int main() {
    StockTracker tracker;
    init_stock_tracker(&tracker);

    add_stock(&tracker, "AAPL", 150.00, 10000);
    add_stock(&tracker, "MSFT", 100.00, 5000);
    add_stock(&tracker, "GOOG", 200.00, 2000);

    while (1) {
        system("clear");
        print_stocks(&tracker);
        update_stock_prices(&tracker);
        sleep(1);
    }

    return 0;
}