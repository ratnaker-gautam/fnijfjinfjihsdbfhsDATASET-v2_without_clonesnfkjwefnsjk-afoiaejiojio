//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PRICE_LEN 20
#define MAX_COMPANY_LEN 100
#define MAX_COUNT 100

typedef struct {
    char name[MAX_COMPANY_LEN];
    char price[MAX_PRICE_LEN];
} Company;

typedef struct {
    int count;
    Company companies[MAX_COUNT];
} StockTracker;

int main() {
    StockTracker tracker;

    srand(time(0));

    for (int i = 0; i < MAX_COUNT; i++) {
        tracker.companies[i].name[0] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[1] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[2] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[3] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[4] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[5] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[6] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[7] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[8] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[9] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[10] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[11] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[12] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[13] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[14] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[15] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[16] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[17] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[18] = (char)(rand() % 26 + 'A');
        tracker.companies[i].name[19] = (char)(rand() % 26 + 'A');

        tracker.companies[i].price[0] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[1] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[2] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[3] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[4] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[5] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[6] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[7] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[8] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[9] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[10] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[11] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[12] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[13] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[14] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[15] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[16] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[17] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[18] = (char)(rand() % 10 + '0');
        tracker.companies[i].price[19] = (char)(rand() % 10 + '0');
    }

    for (int i = 0; i < MAX_COUNT; i++) {
        printf("%s %s\n", tracker.companies[i].name, tracker.companies[i].price);
    }

    return 0;
}