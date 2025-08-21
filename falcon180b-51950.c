//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMPANIES 100
#define MAX_STOCK_NAME_LENGTH 20
#define MAX_STOCK_SYMBOL_LENGTH 10

typedef struct {
    char name[MAX_STOCK_NAME_LENGTH];
    char symbol[MAX_STOCK_SYMBOL_LENGTH];
    double current_price;
} Stock;

Stock companies[MAX_COMPANIES];
int num_companies = 0;

void add_company(char* name, char* symbol, double current_price) {
    if (num_companies >= MAX_COMPANIES) {
        printf("Error: Maximum number of companies reached.\n");
        return;
    }

    strcpy(companies[num_companies].name, name);
    strcpy(companies[num_companies].symbol, symbol);
    companies[num_companies].current_price = current_price;

    num_companies++;
}

void update_price(char* symbol, double new_price) {
    int i;
    for (i = 0; i < num_companies; i++) {
        if (strcmp(companies[i].symbol, symbol) == 0) {
            companies[i].current_price = new_price;
            printf("Price updated for %s (%s): $%.2f\n", companies[i].name, companies[i].symbol, new_price);
            break;
        }
    }
}

void display_companies() {
    int i;
    printf("Current stock prices:\n");
    for (i = 0; i < num_companies; i++) {
        printf("%-20s %-10s $%.2f\n", companies[i].name, companies[i].symbol, companies[i].current_price);
    }
}

int main() {
    add_company("Google", "GOOG", 1234.56);
    add_company("Apple", "AAPL", 789.12);
    add_company("Microsoft", "MSFT", 456.78);

    display_companies();

    update_price("AAPL", 1012.34);

    display_companies();

    return 0;
}