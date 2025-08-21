//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <stdarg.h>
#include <stdbool.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50
#define MAX_HISTORY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int volume;
    time_t timestamp;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, double price, int volume) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Too many stocks\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].volume = volume;
    stocks[num_stocks].timestamp = time(NULL);

    num_stocks++;
}

void print_stock_history() {
    printf("Stock History:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s %.2f %d %s\n", stocks[i].name, stocks[i].price, stocks[i].volume, ctime(&stocks[i].timestamp));
    }
}

void track_stock(char* name) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(name, stocks[i].name) == 0) {
            printf("Current price of %s: %.2f\n", name, stocks[i].price);
            return;
        }
    }

    printf("Error: Stock not found\n");
}

int main() {
    add_stock("AAPL", 150.00, 100000);
    add_stock("MSFT", 200.00, 50000);
    add_stock("GOOG", 1000.00, 20000);

    print_stock_history();

    track_stock("AAPL");
    track_stock("MSFT");
    track_stock("GOOG");
    track_stock("TSLA");

    return 0;
}