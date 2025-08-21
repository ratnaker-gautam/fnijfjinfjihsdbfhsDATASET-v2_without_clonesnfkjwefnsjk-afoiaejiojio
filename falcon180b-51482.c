//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: single-threaded
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME 20
#define MAX_PRICE 10
#define MAX_VOLUME 10

struct stock {
    char name[MAX_NAME];
    float price;
    int volume;
};

struct stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, float price, int volume) {
    struct stock* new_stock = &stocks[num_stocks];
    strcpy(new_stock->name, name);
    new_stock->price = price;
    new_stock->volume = volume;
    num_stocks++;
}

void update_stock(int index, float price, int volume) {
    stocks[index].price = price;
    stocks[index].volume = volume;
}

void remove_stock(int index) {
    for (int i = index; i < num_stocks - 1; i++) {
        stocks[i] = stocks[i + 1];
    }
    num_stocks--;
}

void display_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s | %.2f | %d\n", stocks[i].name, stocks[i].price, stocks[i].volume);
    }
}

int main() {
    add_stock("AAPL", 100.0, 5000);
    add_stock("GOOG", 50.0, 10000);
    add_stock("MSFT", 75.0, 1500);

    display_stocks();

    update_stock(0, 110.0, 6000);

    display_stocks();

    remove_stock(2);

    display_stocks();

    return 0;
}