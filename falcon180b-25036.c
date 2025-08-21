//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPANIES 100
#define MAX_STOCK_NAME_LENGTH 20
#define MAX_SHARES 100000

typedef struct {
    char name[MAX_STOCK_NAME_LENGTH];
    int shares;
    double price;
} company_t;

company_t companies[MAX_COMPANIES];
int num_companies;

void add_company(char* name, int shares, double price) {
    strcpy(companies[num_companies].name, name);
    companies[num_companies].shares = shares;
    companies[num_companies].price = price;
    num_companies++;
}

void print_companies() {
    printf("Company\tShares\tPrice\n");
    for (int i = 0; i < num_companies; i++) {
        printf("%s\t%d\t$%.2f\n", companies[i].name, companies[i].shares, companies[i].price);
    }
}

void buy_shares(char* name, int num_shares) {
    for (int i = 0; i < num_companies; i++) {
        if (!strcmp(companies[i].name, name)) {
            if (num_shares > companies[i].shares) {
                printf("Not enough shares available.\n");
            } else {
                companies[i].shares -= num_shares;
                printf("%d shares of %s bought.\n", num_shares, name);
            }
            return;
        }
    }
    printf("Company not found.\n");
}

void sell_shares(char* name, int num_shares) {
    for (int i = 0; i < num_companies; i++) {
        if (!strcmp(companies[i].name, name)) {
            if (num_shares > companies[i].shares) {
                printf("Not enough shares owned.\n");
            } else {
                companies[i].shares += num_shares;
                printf("%d shares of %s sold.\n", num_shares, name);
            }
            return;
        }
    }
    printf("Company not found.\n");
}

int main() {
    add_company("AAPL", 10000, 150.00);
    add_company("MSFT", 20000, 100.00);
    add_company("GOOG", 30000, 75.00);

    print_companies();

    buy_shares("AAPL", 500);
    sell_shares("AAPL", 200);

    print_companies();

    return 0;
}