//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_COMPANIES 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Company;

void displayHeader() {
    printf("\n===========================================\n");
    printf("      CYBERPUNK STOCK MARKET TRACKER\n");
    printf("===========================================\n");
}

void displayCompany(Company *company) {
    printf("Company: %-16s Current Price: $%.2f Change: %.2f%%\n",
            company->name, company->price, company->change);
}

void updatePrices(Company *companies, int num_companies) {
    for (int i = 0; i < num_companies; i++) {
        float volatility = ((rand() % 100) - 50) / 100.0; // Random volatility between -0.50 and 0.50
        companies[i].change = volatility * 100; // Convert to percentage
        companies[i].price += companies[i].price * (volatility / 100); // Update the stock price
        if (companies[i].price < 0) companies[i].price = 0; // Prevent negative prices
    }
}

void displayAllCompanies(Company *companies, int num_companies) {
    for (int i = 0; i < num_companies; i++) {
        displayCompany(&companies[i]);
    }
}

void configureCompanies(Company *companies) {
    const char *names[MAX_COMPANIES] = {"Netrunner Corp", "Synthwave Inc", "Tech Wasteland", 
                                         "Circuit City", "HoloTech", "DataMine Solutions", 
                                         "Neon Dreams LLC", "Pixelated Reality", "Quantum Byte", 
                                         "Aether Robotics"};
    
    for (int i = 0; i < MAX_COMPANIES; i++) {
        strncpy(companies[i].name, names[i], MAX_NAME_LENGTH);
        companies[i].price = (float)((rand() % 1000) + 1); // Price between 1 and 1000
        companies[i].change = 0.0;
    }
}

void clearScreen() {
    printf("\033[2J\033[H"); // ANSI escape codes to clear screen
}

int main() {
    Company companies[MAX_COMPANIES];
    srand(time(NULL)); // Seed for randomness

    configureCompanies(companies);
    
    while (1) {
        clearScreen();
        displayHeader();
        displayAllCompanies(companies, MAX_COMPANIES);
        
        printf("\n<< Monitoring the prices of the Cyberpunk Market... >>\n");
        sleep(2); // Pause for dramatic effect
        updatePrices(companies, MAX_COMPANIES);
    }

    return 0;
}