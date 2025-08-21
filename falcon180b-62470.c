//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define NUM_COMPANIES 10
#define NUM_SHARES 1000
#define NUM_DAYS 30

struct company {
    char name[20];
    double price;
    double prev_price;
    int shares;
    int prev_shares;
};

struct company companies[NUM_COMPANIES];

void init_companies() {
    for (int i = 0; i < NUM_COMPANIES; i++) {
        sprintf(companies[i].name, "Company %d", i + 1);
        companies[i].price = rand() % 1000;
        companies[i].prev_price = companies[i].price;
        companies[i].shares = NUM_SHARES;
        companies[i].prev_shares = companies[i].shares;
    }
}

void print_companies() {
    for (int i = 0; i < NUM_COMPANIES; i++) {
        printf("%s: %.2f (+/-) %.2f | Shares: %d\n", companies[i].name, companies[i].price, companies[i].price - companies[i].prev_price, companies[i].shares);
    }
}

void update_companies() {
    for (int i = 0; i < NUM_COMPANIES; i++) {
        companies[i].price += rand() % 50 - 25;
        companies[i].shares += rand() % 100 - 50;
    }
}

int main() {
    srand(time(NULL));
    init_companies();

    for (int day = 1; day <= NUM_DAYS; day++) {
        printf("Day %d:\n", day);
        print_companies();
        update_companies();
        printf("\n");
    }

    return 0;
}