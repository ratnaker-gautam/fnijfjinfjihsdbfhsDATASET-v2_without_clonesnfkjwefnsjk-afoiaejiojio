//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SYMBOLS 100
#define MAX_LEN 50

typedef struct {
    char symbol[MAX_LEN];
    float price;
    time_t last_updated;
} Stock;

void init_stocks(Stock stocks[MAX_SYMBOLS], int len) {
    for (int i = 0; i < len; i++) {
        strcpy(stocks[i].symbol, "");
        stocks[i].price = 0.0;
        stocks[i].last_updated = 0;
    }
}

int find_stock(Stock stocks[MAX_SYMBOLS], char symbol[MAX_LEN], int len) {
    for (int i = 0; i < len; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            return i;
        }
    }
    return -1;
}

void add_stock(Stock *stock, char symbol[MAX_LEN], float price) {
    strcpy(stock->symbol, symbol);
    stock->price = price;
    stock->last_updated = time(NULL);
}

void update_stock(Stock *stock, float price) {
    stock->price = price;
    stock->last_updated = time(NULL);
}

void print_stocks(Stock stocks[MAX_SYMBOLS], int len) {
    printf("+---------------------------------------+\n");
    printf("| Stock          | Price     | Last Updated |\n");
    printf("+---------------------------------------+\n");
    for (int i = 0; i < len; i++) {
        printf("| %-15s | %.2f | %s |\n", stocks[i].symbol, stocks[i].price, ctime(&stocks[i].last_updated));
    }
    printf("+---------------------------------------+\n");
}

int main() {
    Stock market[MAX_SYMBOLS];
    int len = 0;
    char symbol[MAX_LEN];
    float price;

    init_stocks(market, MAX_SYMBOLS);

    while (1) {
        printf("Enter symbol (or q to quit): ");
        scanf("%s", symbol);
        if (symbol[0] == 'q') {
            break;
        }

        printf("Enter price: ");
        scanf("%f", &price);

        int index = find_stock(market, symbol, len);
        if (index == -1) {
            add_stock(&market[len], symbol, price);
            len++;
            printf("Added new stock.\n");
        } else {
            update_stock(&market[index], price);
            printf("Updated existing stock.\n");
        }

        print_stocks(market, len);
    }

    return 0;
}