//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define STOCK_NAME_LEN 32
#define STOCK_HISTORY_LEN 10

typedef struct {
    char name[STOCK_NAME_LEN];
    double price;
    double change;
    time_t timestamp;
} Stock;

void print_stock(Stock *s) {
    printf("%-32s $%.2f (+/-%.2f) %s\n", s->name, s->price, s->change, ctime(&s->timestamp));
}

int compare_stocks(const void *a, const void *b) {
    const Stock *s1 = a;
    const Stock *s2 = b;

    if (s1->price > s2->price) {
        return -1;
    } else if (s1->price < s2->price) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    Stock stocks[100];
    int num_stocks = 0;

    srand(time(NULL));

    for (int i = 0; i < 100; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].price = rand() % 1000;
        stocks[i].change = rand() % 100 - 50;
        stocks[i].timestamp = time(NULL);

        if (stocks[i].price > 0) {
            num_stocks++;
        }
    }

    qsort(stocks, num_stocks, sizeof(Stock), compare_stocks);

    printf("Post-Apocalyptic Stock Market Tracker\n");
    printf("------------------------------------\n");

    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }

    return 0;
}