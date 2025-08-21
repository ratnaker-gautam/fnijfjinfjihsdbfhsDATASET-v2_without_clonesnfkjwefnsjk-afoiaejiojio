//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_COMPANIES 1000
#define MAX_SYMBOLS 10
#define MAX_PRICES 100

typedef struct {
    char symbol[MAX_SYMBOLS];
    double prices[MAX_PRICES];
} company_t;

company_t companies[MAX_COMPANIES];

int num_companies = 0;

void add_company(char* symbol) {
    for (int i = 0; i < num_companies; i++) {
        if (strcmp(symbol, companies[i].symbol) == 0) {
            printf("Company already exists.\n");
            return;
        }
    }

    strncpy(companies[num_companies].symbol, symbol, MAX_SYMBOLS);
    num_companies++;
}

void add_price(char* symbol, double price) {
    for (int i = 0; i < num_companies; i++) {
        if (strcmp(symbol, companies[i].symbol) == 0) {
            if (companies[i].prices[MAX_PRICES - 1] == 0) {
                companies[i].prices[MAX_PRICES - 1] = price;
            } else {
                printf("Price already exists.\n");
            }
            return;
        }
    }

    printf("Company not found.\n");
}

void print_prices(char* symbol) {
    for (int i = 0; i < num_companies; i++) {
        if (strcmp(symbol, companies[i].symbol) == 0) {
            for (int j = 0; j < MAX_PRICES; j++) {
                if (companies[i].prices[j]!= 0) {
                    printf("%lf\n", companies[i].prices[j]);
                }
            }
            return;
        }
    }

    printf("Company not found.\n");
}

int main() {
    add_company("AAPL");
    add_price("AAPL", 100.0);
    add_price("AAPL", 101.0);
    add_company("GOOG");
    add_price("GOOG", 200.0);
    add_price("GOOG", 201.0);

    print_prices("AAPL");
    print_prices("GOOG");

    return 0;
}