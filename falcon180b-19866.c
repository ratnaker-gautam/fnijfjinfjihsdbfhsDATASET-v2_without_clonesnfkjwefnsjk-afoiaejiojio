//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_COMPANIES 100
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 10
#define MAX_SHARES 1000000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double price;
    int shares;
} Company;

int num_companies = 0;
Company companies[MAX_COMPANIES];

void add_company(char* name, char* symbol, double price, int shares) {
    if (num_companies >= MAX_COMPANIES) {
        printf("Error: Maximum number of companies reached.\n");
        return;
    }

    strncpy(companies[num_companies].name, name, MAX_NAME_LENGTH);
    strncpy(companies[num_companies].symbol, symbol, MAX_SYMBOL_LENGTH);
    companies[num_companies].price = price;
    companies[num_companies].shares = shares;

    num_companies++;
}

void update_price(char* symbol, double price) {
    int i;

    for (i = 0; i < num_companies; i++) {
        if (strcmp(companies[i].symbol, symbol) == 0) {
            companies[i].price = price;
            break;
        }
    }
}

void print_companies() {
    int i;

    for (i = 0; i < num_companies; i++) {
        printf("Name: %s\nSymbol: %s\nPrice: $%.2f\nShares: %d\n", companies[i].name, companies[i].symbol, companies[i].price, companies[i].shares);
    }
}

int main() {
    add_company("Apple", "AAPL", 150.00, 1000);
    add_company("Google", "GOOG", 1000.00, 500);
    add_company("Amazon", "AMZN", 2000.00, 250);

    print_companies();

    update_price("AAPL", 160.00);

    print_companies();

    return 0;
}