//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} Company;

void initializeStockMarket(Company stocks[], int count) {
    const char *names[] = {
        "DogeCoin Enterprises",
        "TechnoBuffalo Inc.",
        "Fluffy Unicorns Ltd.",
        "Quantum Leafy Greens Corp.",
        "Galactic Widgets AG",
        "Silly Socks Industries",
        "Magic Carpet Rides Inc.",
        "Unicorn Poop Mining Co.",
        "Banana Peeler Innovations",
        "Rainbow Sprinkles Inc."
    };

    srand(time(0));  // Seed the random number generator

    for (int i = 0; i < count; i++) {
        strcpy(stocks[i].name, names[i]);
        stocks[i].price = (rand() % 1000) / 10.0;  // Price from 0.0 to 100.0
    }
}

void displayStocks(Company stocks[], int count) {
    printf("\n🌟🌟 Welcome to the Wacky Stock Market! 🌟🌟\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s: $%.2f\n", i + 1, stocks[i].name, stocks[i].price);
    }
    printf("-------------------------------------------------\n\n");
}

void fluctuations(Company stocks[], int count) {
    for (int i = 0; i < count; i++) {
        float change = (rand() % 21 - 10) / 100.0;  // Change from -10% to +10%
        stocks[i].price += stocks[i].price * change;
    }
}

void simulateMarket(Company stocks[], int count) {
    for (int day = 1; day <= 5; day++) {
        printf("📅 Day %d in the Wacky Stock Market:\n", day);
        fluctuations(stocks, count);
        displayStocks(stocks, count);
        printf("-------------------------------------------------\n");
        // Sleeping for a second to simulate the passing of a day
        sleep(1);
    }
}

int main() {
    Company stocks[MAX_COMPANIES];
    initializeStockMarket(stocks, MAX_COMPANIES);
    simulateMarket(stocks, MAX_COMPANIES);

    printf("🎉 Thank you for participating in our Wacky Stock Market! 🎉\n");
    return 0;
}