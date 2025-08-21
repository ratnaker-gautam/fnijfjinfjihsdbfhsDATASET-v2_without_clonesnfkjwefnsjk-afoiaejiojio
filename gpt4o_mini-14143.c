//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_COMPANIES 10
#define TICKER_LEN 5
#define NAME_LEN 30

typedef struct {
    char ticker[TICKER_LEN];
    char name[NAME_LEN];
    float price;
    float change;
} Company;

void generate_random_price_change(float *change) {
    *change = ((rand() % 2001) - 1000) / 100.0; // Range -10.00 to 10.00
}

void update_company_price(Company *company) {
    generate_random_price_change(&company->change);
    company->price += company->change;
}

void print_market_overview(Company companies[], int count) {
    printf("\n\t--- The Market Awakens ---\n\n");
    for (int i = 0; i < count; i++) {
        printf("Company: %s (%s) - Price: $%.2f ", companies[i].name, companies[i].ticker, companies[i].price);
        printf("(Change: %.2f)\n", companies[i].change);
    }
    printf("\n\t--- The Market Dream ---\n\n");
}

void initialize_companies(Company companies[], int count) {
    strcpy(companies[0].ticker, "APPL");
    strcpy(companies[0].name, "Apple Inc.");
    companies[0].price = 150.00;
    
    strcpy(companies[1].ticker, "GOOGL");
    strcpy(companies[1].name, "Alphabet Inc.");
    companies[1].price = 2800.00;

    strcpy(companies[2].ticker, "AMZN");
    strcpy(companies[2].name, "Amazon.com Inc.");
    companies[2].price = 3400.00;

    strcpy(companies[3].ticker, "MSFT");
    strcpy(companies[3].name, "Microsoft Corp.");
    companies[3].price = 300.00;

    strcpy(companies[4].ticker, "TSLA");
    strcpy(companies[4].name, "Tesla Inc.");
    companies[4].price = 700.00;

    // Further companies to fill the surreal void of 10
    for (int i = 5; i < count; i++) {
        snprintf(companies[i].ticker, TICKER_LEN, "C%02d", i);
        snprintf(companies[i].name, NAME_LEN, "Company %02d", i);
        companies[i].price = (rand() % 1000) + 1; // Range 1.00 to 1000.00
    }
}

int main() {
    srand(time(0));
    
    Company companies[MAX_COMPANIES];
    initialize_companies(companies, MAX_COMPANIES);
    
    printf("The Wall Street Odyssey begins...\n");
    while (1) {
        update_company_price(&companies[rand() % MAX_COMPANIES]);
        print_market_overview(companies, MAX_COMPANIES);
        usleep(1000000); // Sleep for 1 second to simulate time
    }
    
    return 0;
}