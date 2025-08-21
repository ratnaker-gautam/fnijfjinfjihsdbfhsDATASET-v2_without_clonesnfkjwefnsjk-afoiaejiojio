//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_COMPANIES 100
#define MAX_STOCK_PRICE_HISTORY 1000

typedef struct {
    char name[100];
    float currentPrice;
    int numPriceHistory;
    float priceHistory[MAX_STOCK_PRICE_HISTORY];
    time_t priceHistoryTimestamp[MAX_STOCK_PRICE_HISTORY];
} Company;

Company companies[MAX_COMPANIES];
int numCompanies = 0;

void addCompany(char* name, float currentPrice) {
    strcpy(companies[numCompanies].name, name);
    companies[numCompanies].currentPrice = currentPrice;
    companies[numCompanies].numPriceHistory = 0;
    numCompanies++;
}

void updateCompanyPrice(char* name, float newPrice) {
    int i;
    for(i=0; i<numCompanies; i++) {
        if(strcmp(companies[i].name, name) == 0) {
            companies[i].currentPrice = newPrice;
            companies[i].priceHistory[companies[i].numPriceHistory] = newPrice;
            companies[i].priceHistoryTimestamp[companies[i].numPriceHistory] = time(NULL);
            companies[i].numPriceHistory++;
            break;
        }
    }
}

void printCompanyPriceHistory(char* name) {
    int i;
    for(i=0; i<numCompanies; i++) {
        if(strcmp(companies[i].name, name) == 0) {
            printf("Company: %s\n", companies[i].name);
            printf("Current Price: $%.2f\n", companies[i].currentPrice);
            printf("Price History:\n");
            for(int j=0; j<companies[i].numPriceHistory; j++) {
                printf("%.2f - %s\n", companies[i].priceHistory[j], ctime(&companies[i].priceHistoryTimestamp[j]));
            }
            break;
        }
    }
}

void main() {
    addCompany("Apple", 150.00);
    addCompany("Google", 1000.00);
    addCompany("Microsoft", 200.00);

    updateCompanyPrice("Apple", 160.00);
    updateCompanyPrice("Google", 1100.00);
    updateCompanyPrice("Microsoft", 210.00);

    printCompanyPriceHistory("Apple");
    printCompanyPriceHistory("Google");
    printCompanyPriceHistory("Microsoft");
}