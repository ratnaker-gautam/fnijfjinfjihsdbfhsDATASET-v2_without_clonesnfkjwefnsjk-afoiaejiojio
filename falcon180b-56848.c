//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_COMPANIES 10
#define MAX_STOCKS 100

typedef struct {
    char name[50];
    float price;
    int quantity;
} Stock;

typedef struct {
    char name[50];
    Stock stocks[MAX_STOCKS];
    int numStocks;
} Company;

void initStock(Stock *s) {
    s->price = 0;
    s->quantity = 0;
}

void initCompany(Company *c) {
    c->numStocks = 0;
}

void addStock(Stock *s, float price, int quantity) {
    s->price = price;
    s->quantity = quantity;
}

void addCompany(Company *c, char name[50]) {
    strcpy(c->name, name);
    initCompany(c);
}

void addStockToCompany(Company *c, Stock *s) {
    if (c->numStocks < MAX_STOCKS) {
        c->stocks[c->numStocks] = *s;
        c->numStocks++;
    }
}

void printCompany(Company *c) {
    printf("Company: %s\n", c->name);
    for (int i = 0; i < c->numStocks; i++) {
        printf("  Stock: %s  Price: $%.2f  Quantity: %d\n",
               c->stocks[i].name, c->stocks[i].price, c->stocks[i].quantity);
    }
}

int main() {
    Company companies[MAX_COMPANIES];
    int numCompanies = 0;

    initCompany(&companies[numCompanies]);
    addCompany(&companies[numCompanies], "Apple");
    addStockToCompany(&companies[numCompanies], &(Stock) {"AAPL", 148.56, 100});
    addStockToCompany(&companies[numCompanies], &(Stock) {"GOOG", 1092.23, 50});

    initCompany(&companies[numCompanies + 1]);
    addCompany(&companies[numCompanies + 1], "Microsoft");
    addStockToCompany(&companies[numCompanies + 1], &(Stock) {"MSFT", 56.12, 200});

    int choice;
    do {
        printf("\n");
        for (int i = 0; i < numCompanies; i++) {
            printCompany(&companies[i]);
        }
        printf("\nEnter the number of the company you want to view: ");
        scanf("%d", &choice);
        if (choice >= 0 && choice < numCompanies) {
            printCompany(&companies[choice]);
        } else {
            printf("Invalid choice.\n");
        }
    } while (choice!= -1);

    return 0;
}