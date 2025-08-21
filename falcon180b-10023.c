//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_DAYS 365

typedef struct {
    char name[50];
    double price;
    int volume;
    int day;
} Stock;

Stock stocks[MAX_STOCKS];

void init_stocks() {
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].price = 0;
        stocks[i].volume = 0;
        stocks[i].day = 0;
    }
}

void generate_random_stock() {
    srand(time(NULL));
    int index = rand() % MAX_STOCKS;
    stocks[index].name[0] = '\0';
    stocks[index].price = rand() % 1000;
    stocks[index].volume = rand() % 1000;
    stocks[index].day = rand() % MAX_DAYS;
}

void print_stock(Stock stock) {
    printf("Name: %s\n", stock.name);
    printf("Price: $%.2f\n", stock.price);
    printf("Volume: %d\n", stock.volume);
    printf("Day: %d\n\n", stock.day);
}

void print_stocks() {
    for (int i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].name[0]!= '\0') {
            print_stock(stocks[i]);
        }
    }
}

void main() {
    init_stocks();
    for (int i = 0; i < 10; i++) {
        generate_random_stock();
    }
    print_stocks();
}