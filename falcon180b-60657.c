//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SYMBOLS 100
#define MAX_COMPANIES 1000
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 10

struct company {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double price;
};

int num_companies = 0;
struct company companies[MAX_COMPANIES];

void add_company(char* name, char* symbol, double price) {
    num_companies++;
    strcpy(companies[num_companies-1].name, name);
    strcpy(companies[num_companies-1].symbol, symbol);
    companies[num_companies-1].price = price;
}

int main() {
    add_company("Apple Inc.", "AAPL", 150.23);
    add_company("Microsoft Corporation", "MSFT", 246.82);
    add_company("Amazon.com Inc.", "AMZN", 3456.78);
    add_company("Tesla Inc.", "TSLA", 789.01);
    add_company("Facebook Inc.", "FB", 277.89);

    char search_symbol[MAX_SYMBOL_LENGTH];
    printf("Enter a stock symbol to search for: ");
    scanf("%s", search_symbol);

    int found_company = 0;
    for(int i=0; i<num_companies; i++) {
        if(strcmp(companies[i].symbol, search_symbol) == 0) {
            printf("Found company: %s (%s)\n", companies[i].name, companies[i].symbol);
            printf("Current price: $%.2f\n", companies[i].price);
            found_company = 1;
            break;
        }
    }

    if(found_company == 0) {
        printf("Company not found.\n");
    }

    return 0;
}