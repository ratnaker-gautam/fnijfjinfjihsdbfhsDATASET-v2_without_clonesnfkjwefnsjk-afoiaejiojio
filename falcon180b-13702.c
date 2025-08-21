//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 100
#define MAX_PRICE_DECIMALS 6

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    time_t last_updated;
} Stock;

void update_stock_prices(Stock stocks[], int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        // Simulate random price changes
        stocks[i].price += (rand() % 101) - 50;
        stocks[i].last_updated = time(NULL);
    }
}

int compare_stocks(const void *a, const void *b) {
    const Stock *stock_a = a;
    const Stock *stock_b = b;

    if (stock_a->price > stock_b->price) {
        return -1;
    } else if (stock_a->price < stock_b->price) {
        return 1;
    } else {
        return 0;
    }
}

void print_stock_table(Stock stocks[], int num_stocks) {
    printf("+-----------------+--------+\n");
    printf("| Name            | Price   |\n");
    printf("+-----------------+--------+\n");

    qsort(stocks, num_stocks, sizeof(Stock), compare_stocks);

    for (int i = 0; i < num_stocks; i++) {
        printf("| %-20.20s | $%.6f |\n", stocks[i].name, stocks[i].price);
    }

    printf("+-----------------+--------+\n");
}

int main() {
    srand(time(NULL));

    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    while (num_stocks < MAX_STOCKS) {
        printf("Enter a stock name (or type 'done' to finish): ");
        char name[MAX_NAME_LEN];
        fgets(name, MAX_NAME_LEN, stdin);

        if (strcmp(name, "done") == 0) {
            break;
        }

        stocks[num_stocks].name[0] = toupper(name[0]);
        strcpy(stocks[num_stocks].name + 1, &name[1]);
        num_stocks++;
    }

    while (1) {
        update_stock_prices(stocks, num_stocks);
        print_stock_table(stocks, num_stocks);

        printf("\nPress any key to update prices...\n");
        getchar();
    }

    return 0;
}