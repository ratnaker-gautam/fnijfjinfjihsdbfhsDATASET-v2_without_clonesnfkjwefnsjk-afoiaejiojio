//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_STOCKS 10
#define MAX_DAYS 100

typedef struct {
    char name[20];
    double price;
    int day;
} Stock;

void init_stock(Stock* s) {
    s->price = rand() % 1000;
    s->day = 0;
    strcpy(s->name, "Stock");
    s->name[7] = '0' + rand() % 10;
}

void print_stock(Stock s) {
    printf("%s: $%.2f\n", s.name, s.price);
}

int main() {
    srand(time(NULL));

    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    while (num_stocks < MAX_STOCKS) {
        init_stock(&stocks[num_stocks]);
        num_stocks++;
    }

    int day = 0;
    while (day < MAX_DAYS) {
        system("clear");
        printf("Day %d\n", day + 1);

        for (int i = 0; i < num_stocks; i++) {
            print_stock(stocks[i]);
        }

        printf("\n");

        for (int i = 0; i < num_stocks; i++) {
            stocks[i].price += rand() % 50 - 25;
            stocks[i].day++;
        }

        day++;
    }

    return 0;
}