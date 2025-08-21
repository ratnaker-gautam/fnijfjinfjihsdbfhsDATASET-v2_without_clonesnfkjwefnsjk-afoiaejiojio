//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMPANIES 100
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double price;
} Company;

int num_companies = 0;
Company companies[MAX_COMPANIES];

void add_company(char* name, char* symbol, double price) {
    if (num_companies >= MAX_COMPANIES) {
        printf("Error: Maximum number of companies reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_companies; i++) {
        if (strcmp(companies[i].symbol, symbol) == 0) {
            printf("Error: Company with symbol '%s' already exists.\n", symbol);
            return;
        }
    }

    strcpy(companies[num_companies].name, name);
    strcpy(companies[num_companies].symbol, symbol);
    companies[num_companies].price = price;
    num_companies++;
}

void update_price(char* symbol, double price) {
    int i;
    for (i = 0; i < num_companies; i++) {
        if (strcmp(companies[i].symbol, symbol) == 0) {
            companies[i].price = price;
            printf("Price for %s updated to $%.2f.\n", companies[i].name, price);
            return;
        }
    }

    printf("Error: Company with symbol '%s' not found.\n", symbol);
}

void print_companies() {
    printf("Name\tSymbol\tPrice\n");
    for (int i = 0; i < num_companies; i++) {
        printf("%s\t%s\t$%.2f\n", companies[i].name, companies[i].symbol, companies[i].price);
    }
}

int main() {
    add_company("Apple Inc.", "AAPL", 122.34);
    add_company("Microsoft Corporation", "MSFT", 108.12);
    add_company("Amazon.com Inc.", "AMZN", 1756.46);

    print_companies();

    update_price("AAPL", 124.56);

    print_companies();

    return 0;
}