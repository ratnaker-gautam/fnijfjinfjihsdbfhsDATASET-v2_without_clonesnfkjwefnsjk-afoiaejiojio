//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 100

typedef struct {
    char name[50];
    char ticker[10];
    float last_price;
    float day_high;
    float day_low;
    float open_price;
    int volume;
} Company;

typedef struct {
    Company companies[MAX_COMPANIES];
    int company_count;
} Market;

void initialize_market(Market *market) {
    market->company_count = 0;
}

void add_company(Market *market, const char *name, const char *ticker, float last_price,
                 float day_high, float day_low, float open_price, int volume) {
    if (market->company_count < MAX_COMPANIES) {
        Company new_company;
        strncpy(new_company.name, name, sizeof(new_company.name) - 1);
        strncpy(new_company.ticker, ticker, sizeof(new_company.ticker) - 1);
        new_company.last_price = last_price;
        new_company.day_high = day_high;
        new_company.day_low = day_low;
        new_company.open_price = open_price;
        new_company.volume = volume;

        market->companies[market->company_count++] = new_company;
    } else {
        printf("Market can hold a maximum of %d companies.\n", MAX_COMPANIES);
    }
}

void display_market_stats(const Market *market) {
    printf("----- Stock Market Overview -----\n");
    for (int i = 0; i < market->company_count; i++) {
        printf("Company: %s (%s)\n", market->companies[i].name, market->companies[i].ticker);
        printf("Last Price: $%.2f\n", market->companies[i].last_price);
        printf("Day High: $%.2f\n", market->companies[i].day_high);
        printf("Day Low: $%.2f\n", market->companies[i].day_low);
        printf("Open Price: $%.2f\n", market->companies[i].open_price);
        printf("Volume: %d\n", market->companies[i].volume);
        printf("---------------------------------\n");
    }
}

void update_company_price(Market *market, const char *ticker, float new_price) {
    for (int i = 0; i < market->company_count; i++) {
        if (strcmp(market->companies[i].ticker, ticker) == 0) {
            market->companies[i].last_price = new_price;
            printf("%s's new price is $%.2f.\n", market->companies[i].name, new_price);
            return;
        }
    }
    printf("Company with ticker %s not found!\n", ticker);
}

void simulate_market_updates(Market *market) {
    srand(time(0));
    for (int i = 0; i < market->company_count; i++) {
        float delta = (rand() % 100) / 100.0 - 0.5; // Random change between -0.5 and 0.5
        update_company_price(market, market->companies[i].ticker, market->companies[i].last_price + delta);
    }
}

int main() {
    Market market;
    initialize_market(&market);

    // Adding companies to the market akin to Holmes investigating various parties
    add_company(&market, "Sherlock Investments", "SHLK", 125.75, 128.00, 124.50, 126.50, 1500);
    add_company(&market, "Watson Health Inc.", "WHTN", 58.40, 60.00, 57.20, 58.00, 800);
    add_company(&market, "Elementary Energy Co.", "ELEC", 33.50, 35.00, 32.00, 34.00, 1000);
    add_company(&market, "Baker Street Brokers", "BKST", 77.25, 80.00, 75.00, 78.00, 900);

    display_market_stats(&market);

    // Simulating market updates as if Holmes and Watson are observing the fluctuations
    printf("-------Simulating Market Updates-------\n");
    simulate_market_updates(&market);
    
    // Display updated stats
    display_market_stats(&market);

    // Perhaps, Holmes is interested in one particular stock
    printf("-------Querying a specific stock-------\n");
    update_company_price(&market, "SHLK", 130.00);

    // Final stat overview including an investigation of the changes
    display_market_stats(&market);

    return 0;
}