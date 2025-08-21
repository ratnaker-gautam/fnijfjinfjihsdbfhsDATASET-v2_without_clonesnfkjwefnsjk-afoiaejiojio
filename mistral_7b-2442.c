//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[50];
    float current_price;
    float previous_price;
    float change_percentage;
} Stock;

#define MAX_COMPANIES 20

void update_prices(Stock companies[], int num_companies) {
    float total_change = 0.0;
    time_t now;
    struct tm *ltm;

    for (int i = 0; i < num_companies; i++) {
        companies[i].previous_price = companies[i].current_price;

        time(&now);
        ltm = localtime(&now);

        float random_change = ((float) rand() / RAND_MAX) * 0.01;
        companies[i].current_price = companies[i].previous_price + random_change;

        companies[i].change_percentage = ((companies[i].current_price - companies[i].previous_price) / companies[i].previous_price) * 100.0;
        total_change += companies[i].change_percentage;
    }

    printf("\nUpdating stock prices for: ");
    for (int i = 0; i < num_companies; i++) {
        printf("%s ", companies[i].name);
    }
    printf("\n");

    printf("Total change: %.2f%%\n", total_change);
}

void display_prices(Stock companies[], int num_companies) {
    printf("\nCompany\tCurrent Price\tPrevious Price\tChange Percentage\n");

    for (int i = 0; i < num_companies; i++) {
        printf("%s\t%.2f\t\t%.2f\t\t%.2f%%\n", companies[i].name, companies[i].current_price, companies[i].previous_price, companies[i].change_percentage);
    }
}

int main() {
    Stock companies[MAX_COMPANIES];
    int num_companies = 0;

    strcpy(companies[0].name, "Apple");
    strcpy(companies[1].name, "Microsoft");
    strcpy(companies[2].name, "Amazon");
    strcpy(companies[3].name, "Facebook");
    strcpy(companies[4].name, "Google");

    num_companies = 5;

    srand(time(NULL));

    while (1) {
        update_prices(companies, num_companies);
        display_prices(companies, num_companies);
        printf("\nPress any key to update and display stock prices again...\n");
        getchar();
        system("clear"); // or cls on Windows
    }

    return 0;
}