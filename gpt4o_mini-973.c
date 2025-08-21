//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float currentPrice;
    float previousPrice;
} Company;

void initializeCompanies(Company companies[], int *count) {
    strcpy(companies[0].name, "Dragon Steel");
    companies[0].currentPrice = 150.00;
    companies[0].previousPrice = 155.00;

    strcpy(companies[1].name, "Elven Gems");
    companies[1].currentPrice = 200.00;
    companies[1].previousPrice = 210.00;

    strcpy(companies[2].name, "Dwarven Iron");
    companies[2].currentPrice = 135.50;
    companies[2].previousPrice = 130.75;

    strcpy(companies[3].name, "Wizardry Spells");
    companies[3].currentPrice = 300.00;
    companies[3].previousPrice = 295.00;

    strcpy(companies[4].name, "Potion Masters");
    companies[4].currentPrice = 125.00;
    companies[4].previousPrice = 130.00;

    *count = 5; // Number of initialized companies
}

void displayMarket(Company companies[], int count) {
    printf("\n----------------------------------------\n");
    printf("   The Market of Fair Gaia               \n");
    printf("----------------------------------------\n");
    printf("| Company Name       | Current Price | Change (%) |\n");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        float change = (companies[i].currentPrice - companies[i].previousPrice) / companies[i].previousPrice * 100;
        printf("| %-17s | $%-13.2f | %7.2f%%  |\n", companies[i].name, companies[i].currentPrice, change);
    }

    printf("----------------------------------------\n");
}

void updatePrices(Company companies[], int count) {
    for (int i = 0; i < count; i++) {
        float changeFactor = ((rand() % 100) - 50) / 100.0; // Change between -0.5 and 0.5
        companies[i].previousPrice = companies[i].currentPrice;
        companies[i].currentPrice += companies[i].currentPrice * changeFactor; // Update current price
    }
}

void medievalStockMarket(Company companies[], int count) {
    char choice[5];
    do {
        displayMarket(companies, count);

        printf("Shall we change the prices? (yes/no): ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove trailing newline

        if (strcmp(choice, "yes") == 0) {
            updatePrices(companies, count);
        }
    } while(strcmp(choice, "yes") == 0);
}

int main() {
    srand(time(NULL)); // Randomize seed for price variations
    Company companies[MAX_COMPANIES];
    int count;

    initializeCompanies(companies, &count);
    medievalStockMarket(companies, count);

    printf("The Market of Fair Gaia bids you farewell!\n");
    return 0;
}