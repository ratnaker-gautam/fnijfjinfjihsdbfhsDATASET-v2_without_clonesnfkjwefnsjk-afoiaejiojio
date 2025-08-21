//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_COMPANIES 100
#define MAX_SYMBOLS 10

typedef struct {
    char symbol[MAX_SYMBOLS];
    float price;
} Stock;

Stock companies[MAX_COMPANIES];
int num_companies = 0;

void add_company(char* symbol, float price) {
    if (num_companies >= MAX_COMPANIES) {
        printf("Error: Maximum number of companies reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_companies; i++) {
        if (strcmp(companies[i].symbol, symbol) == 0) {
            printf("Error: Duplicate company symbol.\n");
            return;
        }
    }

    strcpy(companies[num_companies].symbol, symbol);
    companies[num_companies].price = price;
    num_companies++;
}

void update_price(char* symbol, float price) {
    int i;
    for (i = 0; i < num_companies; i++) {
        if (strcmp(companies[i].symbol, symbol) == 0) {
            companies[i].price = price;
            return;
        }
    }

    printf("Error: Company not found.\n");
}

void display_companies() {
    printf("Company\tSymbol\tPrice\n");
    for (int i = 0; i < num_companies; i++) {
        printf("%s\t%s\t%.2f\n", companies[i].symbol, companies[i].symbol, companies[i].price);
    }
}

int main() {
    add_company("AAPL", 150.00);
    add_company("MSFT", 100.00);
    add_company("GOOG", 1200.00);
    add_company("AMZN", 1700.00);

    display_companies();

    update_price("AAPL", 160.00);
    update_price("GOOG", 1300.00);

    display_companies();

    return 0;
}