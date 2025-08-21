//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: modular
#include <stdio.h>
#include <string.h>

#define MAX_COMPANIES 10

typedef struct {
    char name[50];
    char ticker[5];
    char industry[20];
    float price;
} Company;

Company companies[MAX_COMPANIES];

void init_companies(Company companies[], const int size) {
    for (int i = 0; i < size; i++) {
        strcpy(companies[i].name, "Company Unknown");
        strcpy(companies[i].ticker, "TICKR_");
        strcpy(companies[i].industry, "Industry Unknown");
        companies[i].price = 0.0;
    }
}

void print_company(const Company company) {
    printf("%-15s | %-10s | %-20s | %.2f\n", company.name, company.ticker, company.industry, company.price);
}

void print_companies(const Company companies[], const int size) {
    printf("\n%-15s | %-10s | %-20s | %-10s\n", "Name", "Ticker", "Industry", "Price");
    for (int i = 0; i < size; i++) {
        print_company(companies[i]);
    }
}

float total_market_value(const Company companies[], const int size) {
    float sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += companies[i].price;
    }
    return sum;
}

void update_price(Company* company, float new_price) {
    company->price = new_price;
}

void update_prices(Company companies[], const int size) {
    for (int i = 0; i < size; i++) {
        update_price(&companies[i], companies[i].price + companies[i].price * 0.05);
    }
}

int main() {
    init_companies(companies, MAX_COMPANIES);
    strcpy(companies[0].name, "Apple Inc.");
    strcpy(companies[0].ticker, "AAPL");
    strcpy(companies[0].industry, "Technology");
    companies[0].price = 150.5;

    strcpy(companies[1].name, "Microsoft Corp.");
    strcpy(companies[1].ticker, "MSFT");
    strcpy(companies[1].industry, "Technology");
    companies[1].price = 220.2;

    print_companies(companies, 2);
    printf("\nTotal market value: %.2f\n", total_market_value(companies, 2));

    update_prices(companies, 2);
    print_companies(companies, 2);
    printf("\nTotal market value: %.2f\n", total_market_value(companies, 2));

    return 0;
}