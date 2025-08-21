//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_COMPANIES 10
#define NAME_LENGTH 50
#define TICKER_LENGTH 10

typedef struct {
    char name[NAME_LENGTH];
    char ticker[TICKER_LENGTH];
    float price;
    float change;
} Company;

void clear_screen() {
    printf("\033[H\033[J");
}

void display_logo() {
    printf("       _.-===-._\n");
    printf("     .'           '.\n");
    printf("    /     CYBER    \\\n");
    printf("   /   STOCK TRACKER \\\n");
    printf("  |                   |\n");
    printf("   \\     [#######]  /\n");
    printf("    '.             .'\n");
    printf("      '-._______.-'\n");
}

void initialize_companies(Company companies[], int count) {
    const char *names[] = {
        "NeuroNet Corp", "Cyberdyne Systems", "HoloTech Innovations",
        "NanoDynamics", "Quantum Computing Inc.", "MechaCorp",
        "SynthWave Enterprises", "TechGuardian", "BioLife Solutions", "VirtuaRealm"
    };
    
    const char *tickers[] = {
        "NNC", "CSYS", "HTI", 
        "NDYN", "QCI", "MC", 
        "SWE", "TG", "BLS", "VR"
    };

    for (int i = 0; i < count; i++) {
        strncpy(companies[i].name, names[i], NAME_LENGTH);
        strncpy(companies[i].ticker, tickers[i], TICKER_LENGTH);
        companies[i].price = (rand() % 100) + (rand() % 100) / 100.0; // Random price between 0 and 100
        companies[i].change = ((rand() % 21) - 10) / 100.0; // Random change between -10% and +10%
    }
}

void update_prices(Company companies[], int count) {
    for (int i = 0; i < count; i++) {
        companies[i].change = ((rand() % 21) - 10) / 100.0; // Update price change
        companies[i].price += companies[i].price * companies[i].change; // Update price based on change
        if (companies[i].price < 0) companies[i].price = 0; // Ensure prices do not go below 0
    }
}

void display_companies(Company companies[], int count) {
    printf("\n%-25s | %-10s | %-10s | %-10s\n", "Company Name", "Ticker", "Price (USD)", "Change (%)");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-25s | %-10s | $%-9.2f | %+-8.2f\n", 
                    companies[i].name, 
                    companies[i].ticker, 
                    companies[i].price, 
                    companies[i].change * 100);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Company companies[MAX_COMPANIES];
    
    initialize_companies(companies, MAX_COMPANIES);

    while (1) {
        clear_screen();
        display_logo();
        update_prices(companies, MAX_COMPANIES);
        display_companies(companies, MAX_COMPANIES);
        
        printf("\nNext update in 5 seconds...\n");
        sleep(5); // Wait for 5 seconds before refreshing
    }

    return 0;
}