//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COMPANIES 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Stock;

void initialize_stocks(Stock stocks[], int count) {
    const char *names[] = {"Fruity Corp", "Nutty Inc.", "Veggie Solutions", "Dairy Dreamers", "Meat Market"};
    for (int i = 0; i < count; i++) {
        snprintf(stocks[i].name, MAX_NAME_LENGTH, "%s", names[i]);
        stocks[i].price = (float)(rand() % 100 + 1); // Simulate a random price between 1 and 100
        stocks[i].change = (float)(rand() % 21 - 10); // Simulate a change between -10 and 10%
    }
}

void display_stocks(Stock stocks[], int count) {
    printf("Welcome to the Wacky Stock Market Tracker!\n");
    printf("Here are today's stocks:\n");
    printf("-------------------------------------------------\n");
    printf("| %-20s | Price ($) | Change (%%) |\n", "Company Name");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-20s | %.2f     | %.2f      |\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("-------------------------------------------------\n");
}

void update_stock_prices(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        float change_factor = ((float)(rand() % 21 - 10) / 100); // Random change between -10% and +10%
        stocks[i].price *= (1 + change_factor); // Update price based on change factor
        stocks[i].change = change_factor * 100; // Update change to reflect the new percentage
    }
}

void funny_advice() {
    const char *advices[] = {
        "Don't put all your eggs in one basket, or they'll scramble!",
        "Remember, investing in potatoes is a-peeling.",
        "If you can't laugh at your losses, you're doing it wrong!",
        "Why invest in stocks when you can invest in chocolate? Better returns!"
    };
    int index = rand() % (sizeof(advices) / sizeof(advices[0]));
    printf("Funny Advice: %s\n", advices[index]);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Stock stocks[MAX_COMPANIES];
    initialize_stocks(stocks, MAX_COMPANIES);

    int running = 1;

    while (running) {
        display_stocks(stocks, MAX_COMPANIES);
        funny_advice();

        printf("Press 1 to refresh stock prices, or any other key to exit: ");
        char choice;
        scanf(" %c", &choice);

        if (choice != '1') {
            running = 0;
            printf("Thanks for using the Wacky Stock Market Tracker! Stay nutty!\n");
        } else {
            update_stock_prices(stocks, MAX_COMPANIES);
            printf("Refreshing stock prices... Hang tight!\n");
        }
    }

    return 0;
}