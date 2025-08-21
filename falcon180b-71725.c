//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPANIES 100
#define MAX_STOCK_PRICE_HISTORY 100

typedef struct {
    char name[50];
    int stock_price_history[MAX_STOCK_PRICE_HISTORY];
    int current_price;
} Company;

void initialize_company(Company *company) {
    strcpy(company->name, "");
    for (int i = 0; i < MAX_STOCK_PRICE_HISTORY; i++) {
        company->stock_price_history[i] = 0;
    }
    company->current_price = 0;
}

void add_price_history(Company *company, int price) {
    for (int i = 0; i < MAX_STOCK_PRICE_HISTORY - 1; i++) {
        company->stock_price_history[i] = company->stock_price_history[i + 1];
    }
    company->stock_price_history[MAX_STOCK_PRICE_HISTORY - 1] = price;
}

void print_company(Company *company) {
    printf("Company name: %s\n", company->name);
    printf("Stock price history:\n");
    for (int i = 0; i < MAX_STOCK_PRICE_HISTORY; i++) {
        printf("%d ", company->stock_price_history[i]);
    }
    printf("\nCurrent price: %d\n", company->current_price);
}

void update_prices(Company companies[], int num_companies) {
    for (int i = 0; i < num_companies; i++) {
        companies[i].current_price = rand() % 1000;
        add_price_history(&companies[i], companies[i].current_price);
    }
}

int main() {
    Company companies[MAX_COMPANIES];
    int num_companies = 0;

    initialize_company(&companies[num_companies]);
    strcpy(companies[num_companies].name, "Company A");
    num_companies++;

    initialize_company(&companies[num_companies]);
    strcpy(companies[num_companies].name, "Company B");
    num_companies++;

    initialize_company(&companies[num_companies]);
    strcpy(companies[num_companies].name, "Company C");
    num_companies++;

    while (1) {
        update_prices(companies, num_companies);
        for (int i = 0; i < num_companies; i++) {
            print_company(&companies[i]);
        }
        sleep(3);
    }

    return 0;
}