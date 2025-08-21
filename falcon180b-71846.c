//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COMPANIES 5
#define MAX_SHARES 1000

struct company {
    char name[50];
    float price;
    int shares;
};

struct portfolio {
    struct company companies[MAX_COMPANIES];
    int num_companies;
};

void init_company(struct company *company) {
    company->price = rand() % 100;
    company->shares = 0;
}

void init_portfolio(struct portfolio *portfolio) {
    portfolio->num_companies = 0;
}

void add_company(struct portfolio *portfolio, char *name) {
    if (portfolio->num_companies >= MAX_COMPANIES) {
        printf("Portfolio is full.\n");
        return;
    }

    struct company *new_company = &portfolio->companies[portfolio->num_companies];
    init_company(new_company);
    strcpy(new_company->name, name);

    portfolio->num_companies++;
}

void buy_shares(struct portfolio *portfolio, char *name, int num_shares) {
    int i;
    for (i = 0; i < portfolio->num_companies; i++) {
        if (strcmp(portfolio->companies[i].name, name) == 0) {
            if (num_shares > portfolio->companies[i].shares) {
                printf("Not enough shares available.\n");
                return;
            }

            portfolio->companies[i].shares -= num_shares;
            portfolio->companies[i].price += (float)num_shares / 100.0;

            return;
        }
    }

    printf("Company not found.\n");
}

void sell_shares(struct portfolio *portfolio, char *name, int num_shares) {
    int i;
    for (i = 0; i < portfolio->num_companies; i++) {
        if (strcmp(portfolio->companies[i].name, name) == 0) {
            if (num_shares > portfolio->companies[i].shares) {
                printf("Not enough shares owned.\n");
                return;
            }

            portfolio->companies[i].shares -= num_shares;
            portfolio->companies[i].price -= (float)num_shares / 100.0;

            return;
        }
    }

    printf("Company not found.\n");
}

void print_portfolio(struct portfolio *portfolio) {
    printf("Portfolio:\n");
    printf("--------------------\n");

    int i;
    for (i = 0; i < portfolio->num_companies; i++) {
        printf("%-20s $%.2f %d shares\n", portfolio->companies[i].name, portfolio->companies[i].price, portfolio->companies[i].shares);
    }

    printf("--------------------\n");
}

int main() {
    srand(time(NULL));

    struct portfolio my_portfolio;
    init_portfolio(&my_portfolio);

    add_company(&my_portfolio, "Apple");
    add_company(&my_portfolio, "Google");
    add_company(&my_portfolio, "Microsoft");

    print_portfolio(&my_portfolio);

    buy_shares(&my_portfolio, "Apple", 100);
    buy_shares(&my_portfolio, "Google", 200);

    print_portfolio(&my_portfolio);

    sell_shares(&my_portfolio, "Apple", 50);
    sell_shares(&my_portfolio, "Google", 100);

    print_portfolio(&my_portfolio);

    return 0;
}