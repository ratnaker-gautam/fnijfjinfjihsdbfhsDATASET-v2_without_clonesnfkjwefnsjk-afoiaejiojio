//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMPANIES 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int shares;
} company;

company companies[MAX_COMPANIES];
int num_companies = 0;

void add_company(char* name, float price, int shares) {
    strcpy(companies[num_companies].name, name);
    companies[num_companies].price = price;
    companies[num_companies].shares = shares;
    num_companies++;
}

void remove_company(int index) {
    if (index >= 0 && index < num_companies) {
        num_companies--;
        for (int i = index; i < num_companies; i++) {
            strcpy(companies[i].name, companies[i+1].name);
            companies[i].price = companies[i+1].price;
            companies[i].shares = companies[i+1].shares;
        }
    }
}

void print_companies() {
    printf("Name\tPrice\tShares\n");
    for (int i = 0; i < num_companies; i++) {
        printf("%s\t%.2f\t%d\n", companies[i].name, companies[i].price, companies[i].shares);
    }
}

void buy_shares(int index, int num_shares) {
    if (index >= 0 && index < num_companies) {
        if (num_shares > 0) {
            companies[index].shares += num_shares;
            printf("Bought %d shares of %s\n", num_shares, companies[index].name);
        } else {
            printf("Invalid number of shares\n");
        }
    } else {
        printf("Invalid company index\n");
    }
}

void sell_shares(int index, int num_shares) {
    if (index >= 0 && index < num_companies) {
        if (num_shares > 0 && num_shares <= companies[index].shares) {
            companies[index].shares -= num_shares;
            printf("Sold %d shares of %s\n", num_shares, companies[index].name);
        } else {
            printf("Invalid number of shares\n");
        }
    } else {
        printf("Invalid company index\n");
    }
}

int main() {
    add_company("Apple", 150.00, 1000);
    add_company("Microsoft", 200.00, 500);
    add_company("Google", 300.00, 200);

    print_companies();

    buy_shares(0, 50);
    sell_shares(1, 100);

    print_companies();

    remove_company(2);

    print_companies();

    return 0;
}