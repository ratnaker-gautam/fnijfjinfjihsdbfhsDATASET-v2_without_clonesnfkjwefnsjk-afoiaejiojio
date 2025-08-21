//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 50
#define COMPANY_NAME_LENGTH 30
#define PRICE_PRECISION 2

typedef struct {
    char name[COMPANY_NAME_LENGTH];
    float current_price;
    float previous_price;
    float change_percent;
} Stock;

void setup_company(Stock* company, const char* name, float price) {
    strcpy(company->name, name);
    company->current_price = price;
    company->previous_price = price;
    company->change_percent = 0.0f;
}

void update_company(Stock* company, float price) {
    company->previous_price = company->current_price;
    company->current_price = price;
    company->change_percent = ((price - company->previous_price) / company->previous_price) * 100.0f;
}

void print_company(const Stock* company) {
    printf("%s | %.2f | %.2f%%\n", company->name, company->current_price, company->change_percent);
}

void print_header() {
    printf("-----------------------------------------------------\n");
    printf("| Stock Name              | Current Price | Change %% |\n");
    printf("-----------------------------------------------------\n");
}

int main() {
    srand(time(NULL));
    Stock companies[MAX_COMPANIES];

    print_header();

    for (int i = 0; i < MAX_COMPANIES; ++i) {
        const char* names[] = {"Apple Inc.", "Microsoft Corp.", "Amazon.com Inc.", "Alphabet Inc.", "Facebook Inc."};
        setup_company(&companies[i], names[i % 5], (float)(rand() / RAND_MAX * 100.0f + 100.0f));
    }

    for (int i = 0; i < 20; ++i) {
        for (int j = 0; j < MAX_COMPANIES; ++j) {
            update_company(&companies[j], (float)(rand() / RAND_MAX * 100.0f + 100.0f));
            print_company(&companies[j]);
        }
        printf("\n");
        system("pause");
        system("cls"); // for Windows, use "clear" for Linux/MacOS
    }

    return 0;
}