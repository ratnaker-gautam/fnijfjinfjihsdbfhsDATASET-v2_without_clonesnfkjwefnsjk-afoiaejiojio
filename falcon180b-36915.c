//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_COMPANIES 100

typedef struct {
    char name[50];
    char symbol[10];
    float price;
    int volume;
} Stock;

typedef struct {
    char name[50];
    Stock stocks[MAX_STOCKS];
    int num_stocks;
} Company;

void generate_random_stock(Stock *stock) {
    srand(time(NULL));
    stock->price = rand() % 1000;
    stock->volume = rand() % 10000;
    sprintf(stock->symbol, "S%d", rand() % 1000);
}

void generate_random_company(Company *company) {
    srand(time(NULL));
    company->num_stocks = rand() % MAX_STOCKS;
    for (int i = 0; i < company->num_stocks; i++) {
        generate_random_stock(&company->stocks[i]);
    }
}

void print_stock(Stock stock) {
    printf("Name: %s\n", stock.name);
    printf("Symbol: %s\n", stock.symbol);
    printf("Price: $%.2f\n", stock.price);
    printf("Volume: %d\n\n", stock.volume);
}

void print_company(Company company) {
    printf("Company Name: %s\n", company.name);
    printf("Stocks:\n");
    for (int i = 0; i < company.num_stocks; i++) {
        print_stock(company.stocks[i]);
    }
}

int main() {
    Company companies[MAX_COMPANIES];
    for (int i = 0; i < MAX_COMPANIES; i++) {
        generate_random_company(&companies[i]);
    }

    int choice;
    while (1) {
        printf("1. Print a random company\n");
        printf("2. Print all companies\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Random Company:\n");
                print_company(companies[rand() % MAX_COMPANIES]);
                break;
            case 2:
                printf("All Companies:\n");
                for (int i = 0; i < MAX_COMPANIES; i++) {
                    print_company(companies[i]);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}