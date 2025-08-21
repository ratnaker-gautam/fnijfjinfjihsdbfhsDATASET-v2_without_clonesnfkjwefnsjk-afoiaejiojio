//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char companyName[MAX_NAME_LENGTH];
    float stockPrice;
    float stockChange;
} Company;

void displayCompanies(Company companies[], int count) {
    printf("\n--- Kingdom of Commerce Stock Market ---\n");
    printf("Company Name                       Price     Change\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s %-10.2f %+6.2f%%\n", companies[i].companyName, companies[i].stockPrice, companies[i].stockChange);
    }
    printf("---------------------------------------------------\n");
}

void updateStockPrices(Company companies[], int count) {
    srand(time(0));

    for (int i = 0; i < count; i++) {
        float change = ((rand() % 100) / 100.0) * (rand() % 2 == 0 ? 1 : -1);
        companies[i].stockPrice += change;
        companies[i].stockChange = change / (companies[i].stockPrice - change) * 100;  // Calculate percentage change
    }
}

void initializeCompanies(Company companies[]) {
    strcpy(companies[0].companyName, "Dragon's Gold Mining");
    companies[0].stockPrice = 150.25;
    
    strcpy(companies[1].companyName, "Elven Archery Supplies");
    companies[1].stockPrice = 98.60;
    
    strcpy(companies[2].companyName, "Potion Masters Inc.");
    companies[2].stockPrice = 75.50;

    strcpy(companies[3].companyName, "Dwarven Forge Works");
    companies[3].stockPrice = 120.00;

    strcpy(companies[4].companyName, "Wizardry Academy");
    companies[4].stockPrice = 200.30;

    strcpy(companies[5].companyName, "Knight Armory Ltd.");
    companies[5].stockPrice = 134.75;

    strcpy(companies[6].companyName, "Royal Steed Stables");
    companies[6].stockPrice = 250.90;

    strcpy(companies[7].companyName, "Herbs and Spices Market");
    companies[7].stockPrice = 60.20;

    strcpy(companies[8].companyName, "Magical Artifacts Co.");
    companies[8].stockPrice = 300.00;

    strcpy(companies[9].companyName, "Bard's Musical Instruments");
    companies[9].stockPrice = 85.00;
}

int main() {
    Company companies[MAX_COMPANIES];
    initializeCompanies(companies);

    int days = 5;
    for(int i = 0; i < days; i++) {
        printf("Day %d:\n", i + 1);
        displayCompanies(companies, MAX_COMPANIES);
        updateStockPrices(companies, MAX_COMPANIES);
        printf("===============================================\n");
    }

    printf("The stock market hath concluded its trading for the week.\n");
    printf("May the fortunes of the realm's enterprises flourish!\n");

    return 0;
}