//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_HISTORY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int history_index;
    double history[MAX_HISTORY_LEN];
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Too many stocks.\n");
        return;
    }

    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            printf("Error: Duplicate stock.\n");
            return;
        }
    }

    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].history_index = 0;
    stocks[num_stocks].history[0] = price;
    num_stocks++;
}

void update_stock(char* name, double price) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = price;
            stocks[i].history[stocks[i].history_index++] = price;
            if (stocks[i].history_index >= MAX_HISTORY_LEN) {
                stocks[i].history_index = 0;
            }
            break;
        }
    }
}

void display_stocks() {
    printf("Name\tPrice\tHistory\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%.2f\t", stocks[i].name, stocks[i].price);
        int j;
        for (j = 0; j < stocks[i].history_index; j++) {
            printf("%.2f ", stocks[i].history[j]);
        }
        printf("\n");
    }
}

int main() {
    add_stock("AAPL", 100.00);
    add_stock("GOOG", 500.00);
    add_stock("MSFT", 75.00);

    update_stock("AAPL", 105.00);
    update_stock("GOOG", 510.00);

    display_stocks();

    return 0;
}