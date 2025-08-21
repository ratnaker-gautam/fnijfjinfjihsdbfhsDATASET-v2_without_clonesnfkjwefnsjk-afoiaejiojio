//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    double change;
    int volume;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, double price, double change, int volume) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    stocks[num_stocks].name[0] = '\0';
    strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN - 1);
    stocks[num_stocks].price = price;
    stocks[num_stocks].change = change;
    stocks[num_stocks].volume = volume;
    num_stocks++;
}

void print_stocks() {
    printf("Name\tPrice\tChange\tVolume\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-50s\t$%.2f\t$%.2f\t%d\n", stocks[i].name, stocks[i].price, stocks[i].change, stocks[i].volume);
    }
}

int main() {
    srand(time(0));
    add_stock("Food Rations", 5.00, 0.50, 500);
    add_stock("Water Purifier", 10.00, -0.25, 250);
    add_stock("Ammunition", 2.50, 0.10, 1000);
    add_stock("Medicine", 15.00, -0.75, 75);

    while (1) {
        system("clear");
        print_stocks();
        sleep(1);
    }

    return 0;
}