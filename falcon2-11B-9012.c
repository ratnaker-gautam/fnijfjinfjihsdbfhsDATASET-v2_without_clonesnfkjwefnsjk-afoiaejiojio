//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct company {
    char name[50];
    double price;
    double volume;
    int total_value;
};

void print_company(struct company company) {
    printf("%s: %f %f %d\n", company.name, company.price, company.volume, company.total_value);
}

int main() {
    struct company companies[5]; // An array of 5 companies

    // Populate the array with some data
    strcpy(companies[0].name, "Apple");
    companies[0].price = 150.00;
    companies[0].volume = 10000;
    companies[0].total_value = 1500000;

    strcpy(companies[1].name, "Microsoft");
    companies[1].price = 300.00;
    companies[1].volume = 20000;
    companies[1].total_value = 6000000;

    strcpy(companies[2].name, "Amazon");
    companies[2].price = 3500.00;
    companies[2].volume = 50000;
    companies[2].total_value = 17500000;

    strcpy(companies[3].name, "Google");
    companies[3].price = 2500.00;
    companies[3].volume = 80000;
    companies[3].total_value = 20000000;

    strcpy(companies[4].name, "Facebook");
    companies[4].price = 300.00;
    companies[4].volume = 30000;
    companies[4].total_value = 9000000;

    // Print all the companies
    for (int i = 0; i < 5; i++) {
        print_company(companies[i]);
    }

    return 0;
}