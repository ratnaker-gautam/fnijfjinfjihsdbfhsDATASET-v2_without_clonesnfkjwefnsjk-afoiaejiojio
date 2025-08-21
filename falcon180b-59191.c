//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMPANIES 100
#define MAX_STOCK_NAME_LENGTH 50
#define MAX_STOCK_PRICE_LENGTH 10

typedef struct {
    char name[MAX_STOCK_NAME_LENGTH];
    char symbol[MAX_STOCK_NAME_LENGTH];
    double price;
} Stock;

Stock companies[MAX_COMPANIES];
int num_companies = 0;

void add_company(char* name, char* symbol, double price) {
    strcpy(companies[num_companies].name, name);
    strcpy(companies[num_companies].symbol, symbol);
    companies[num_companies].price = price;
    num_companies++;
}

void print_companies() {
    printf("Company Name\tSymbol\tPrice\n");
    for (int i = 0; i < num_companies; i++) {
        printf("%s\t%s\t%.2f\n", companies[i].name, companies[i].symbol, companies[i].price);
    }
}

void search_company(char* name) {
    int index = -1;
    for (int i = 0; i < num_companies; i++) {
        if (strcmp(companies[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Company not found.\n");
    } else {
        printf("Company Name: %s\nSymbol: %s\nPrice: %.2f\n", companies[index].name, companies[index].symbol, companies[index].price);
    }
}

int main() {
    add_company("Apple Inc.", "AAPL", 150.00);
    add_company("Microsoft Corporation", "MSFT", 100.00);
    add_company("Amazon.com Inc.", "AMZN", 2000.00);
    print_companies();
    search_company("Apple Inc.");
    return 0;
}