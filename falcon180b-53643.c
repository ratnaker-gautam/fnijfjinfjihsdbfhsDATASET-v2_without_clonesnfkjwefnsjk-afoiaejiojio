//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMPANIES 100
#define MAX_NAME_LENGTH 20
#define MAX_STOCK_PRICE 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    float stock_price;
} Company;

int num_companies = 0;
Company companies[MAX_COMPANIES];

void add_company(char* name, float stock_price) {
    if (num_companies >= MAX_COMPANIES) {
        printf("Error: Maximum number of companies reached.\n");
        return;
    }
    strcpy(companies[num_companies].name, name);
    companies[num_companies].stock_price = stock_price;
    num_companies++;
}

void display_companies() {
    printf("Stock Market Tracker\n");
    printf("=====================\n");
    printf("Number of companies: %d\n", num_companies);
    for (int i = 0; i < num_companies; i++) {
        printf("%s - $%.2f\n", companies[i].name, companies[i].stock_price);
    }
}

void search_company(char* name) {
    for (int i = 0; i < num_companies; i++) {
        if (strcmp(companies[i].name, name) == 0) {
            printf("%s - $%.2f\n", companies[i].name, companies[i].stock_price);
        }
    }
}

int main() {
    add_company("Apple", 150.00);
    add_company("Microsoft", 200.00);
    add_company("Google", 1000.00);
    display_companies();
    search_company("Google");
    return 0;
}