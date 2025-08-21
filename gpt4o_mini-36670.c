//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMPANIES 100
#define MAX_NAME_LENGTH 50
#define MAX_TICKER_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char ticker[MAX_TICKER_LENGTH];
    float currentPrice;
    float changePercent;
} Company;

Company companies[MAX_COMPANIES];
int companyCount = 0;

void addCompany(const char *name, const char *ticker, float price, float change) {
    if (companyCount < MAX_COMPANIES) {
        strncpy(companies[companyCount].name, name, MAX_NAME_LENGTH);
        strncpy(companies[companyCount].ticker, ticker, MAX_TICKER_LENGTH);
        companies[companyCount].currentPrice = price;
        companies[companyCount].changePercent = change;
        companyCount++;
    } else {
        printf("Max company limit reached. Cannot add more companies.\n");
    }
}

void displayCompanies() {
    printf("\nStock Market Tracker\n");
    printf("--------------------\n");
    printf("%-20s %-10s %-10s %-15s\n", "Company Name", "Ticker", "Price", "Change (%)");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < companyCount; i++) {
        printf("%-20s %-10s $%.2f %-15.2f\n", companies[i].name, companies[i].ticker, companies[i].currentPrice, companies[i].changePercent);
    }
}

void updateCompanyPrice(const char *ticker, float newPrice, float newChange) {
    for (int i = 0; i < companyCount; i++) {
        if (strcmp(companies[i].ticker, ticker) == 0) {
            companies[i].currentPrice = newPrice;
            companies[i].changePercent = newChange;
            printf("Updated %s (%s) to new price: $%.2f, change: %.2f%%\n", 
                   companies[i].name, companies[i].ticker, newPrice, newChange);
            return;
        }
    }
    printf("Company with ticker %s not found.\n", ticker);
}

void simulatePriceChange() {
    for (int i = 0; i < companyCount; i++) {
        float change = (rand() % 100) / 100.0 - 0.5;  // Random change between -0.5 to 0.5
        float priceChange = companies[i].currentPrice * change; // Calculate price change
        updateCompanyPrice(companies[i].ticker, companies[i].currentPrice + priceChange, change * 100);
    }
}

int main() {
    addCompany("Apple Inc.", "AAPL", 150.00, 0.00);
    addCompany("Google LLC", "GOOGL", 2800.00, 0.00);
    addCompany("Tesla Inc.", "TSLA", 800.00, 0.00);
    addCompany("Amazon.com Inc.", "AMZN", 3400.00, 0.00);
    addCompany("Microsoft Corp.", "MSFT", 299.00, 0.00);

    displayCompanies();  // Display the initial companies

    while (1) {
        sleep(5);  // Simulate a delay for stock price updates
        printf("\nSimulating market updates...\n");
        simulatePriceChange();  // Update the prices randomly
        displayCompanies();  // Display updated companies
    }

    return 0;
}