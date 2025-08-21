//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 20
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    float price;
    float change; // Percentage change
} Stock;

void displayHeader() {
    printf("\n----------------------------------------------\n");
    printf("       CYBERPUNK STOCK MARKET TRACKER       \n");
    printf("----------------------------------------------\n");
}

void initializeStocks(Stock stocks[], int count) {
    const char *names[] = {
        "NeuralSys Inc.", "SynthCorp", "GigaTech", "Netrunner Solutions", 
        "Quantum Dynamics", "HoloGraphics", "Cyberdyne", "NanoWorks", 
        "Mechanoid Technologies", "BioX Systems", "DataForge", "CryoGen", 
        "RoboCortex", "OpticSaber Inc.", "HackerSafe", "Bionic Innovations"
    };
    
    const char *symbols[] = {
        "NSYS", "SYN", "GTEC", "NSOL", 
        "QDY", "HOG", "CYD", "NWO", 
        "MT", "BXS", "DF", "CXG", 
        "RCT", "OSI", "HST", "BIC"
    };

    srand(time(NULL));

    for (int i = 0; i < count; i++) {
        strncpy(stocks[i].name, names[i], MAX_NAME_LENGTH);
        strncpy(stocks[i].symbol, symbols[i], MAX_SYMBOL_LENGTH);
        stocks[i].price = (float)(rand() % 1000) + (rand() % 100) / 100.0; // price between 0.0 and 999.99
        stocks[i].change = ((float)(rand() % 200) - 100) / 100.0; // change from -1.0 to +1.0
    }
}

void displayStocks(Stock stocks[], int count) {
    printf("\n\tSTOCK NAME\t\tSYMBOL\t\tPRICE\t\tCHANGE\n");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("\t%-15s\t%-8s\t$%.2f\t%.2f%%\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].change);
    }
}

void updatePrice(Stock *stock) {
    float randomChange = ((float)(rand() % 200) - 100) / 100.0; // Random price change
    stock->price += randomChange;
    stock->change = randomChange;
    if (stock->price < 0) {
        stock->price = 0.0; // prevent negative prices
    }
}

void simulateMarket(Stock stocks[], int count) {
    int simulationDays = 5;
    for (int day = 1; day <= simulationDays; day++) {
        printf("\n--- Day %d ---\n", day);
        for (int i = 0; i < count; i++) {
            updatePrice(&stocks[i]);
        }
        displayStocks(stocks, count);
    }
}

int main() {
    Stock stocks[MAX_COMPANIES];
    displayHeader();
    initializeStocks(stocks, MAX_COMPANIES);
    displayStocks(stocks, MAX_COMPANIES);
    
    simulateMarket(stocks, MAX_COMPANIES);
    
    printf("\n----------------------------------------------\n");
    printf("               END OF SIMULATION             \n");
    printf("----------------------------------------------\n");

    return 0;
}