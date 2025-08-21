//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 10
#define MAX_SYMBOL_LENGTH 10
#define INITIAL_PRICE 50.0

typedef struct {
    char symbol[MAX_SYMBOL_LENGTH + 1];
    float price;
} Company;

Company companies[MAX_COMPANIES];

void initializeCompanies() {
    int i;
    for (i = 0; i < MAX_COMPANIES; i++) {
        strcpy(companies[i].symbol, "ABCD"); // or any other random symbols
        companies[i].price = INITIAL_PRICE;
    }
}

void printCompanyInfo(Company company) {
    printf("Symbol: %s\n", company.symbol);
    printf("Price: %.2f\n", company.price);
}

void updatePrices(Company* companies, int numCompanies) {
    int i;
    time_t currentTime;
    float randomPriceChange;

    time(&currentTime);

    for (i = 0; i < numCompanies; i++) {
        randomPriceChange = (rand() % 51) / 100.0;
        companies[i].price += randomPriceChange;
    }
}

int main() {
    int i;
    srand(time(NULL));

    initializeCompanies();

    while (1) {
        updatePrices(companies, MAX_COMPANIES);

        printf("\n-------------------------\n");
        printf("| Stock Market Update!   |\n");
        printf("-------------------------\n");

        for (i = 0; i < MAX_COMPANIES; i++) {
            printCompanyInfo(companies[i]);
        }

        sleep(1);
    }

    return 0;
}