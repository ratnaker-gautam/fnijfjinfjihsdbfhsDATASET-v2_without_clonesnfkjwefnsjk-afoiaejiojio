//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_COMPANIES 100
#define MAX_HISTORY 100

typedef struct {
    char name[50];
    char symbol[10];
    double price;
} company_t;

typedef struct {
    time_t timestamp;
    double price;
} history_t;

company_t companies[MAX_COMPANIES];
history_t history[MAX_HISTORY];
int num_companies = 0;
int num_history = 0;

void add_company(char* name, char* symbol, double price) {
    if (num_companies >= MAX_COMPANIES) {
        printf("Error: Maximum number of companies reached\n");
        return;
    }
    strcpy(companies[num_companies].name, name);
    strcpy(companies[num_companies].symbol, symbol);
    companies[num_companies].price = price;
    num_companies++;
}

void add_history(double price) {
    if (num_history >= MAX_HISTORY) {
        printf("Error: Maximum number of history entries reached\n");
        return;
    }
    history[num_history].timestamp = time(NULL);
    history[num_history].price = price;
    num_history++;
}

void print_history() {
    printf("History:\n");
    for (int i = 0; i < num_history; i++) {
        printf("%s: $%.2f\n", ctime(&history[i].timestamp), history[i].price);
    }
}

int main() {
    add_company("Apple Inc.", "AAPL", 150.00);
    add_company("Microsoft Corporation", "MSFT", 250.00);
    add_company("Amazon.com Inc.", "AMZN", 3000.00);

    while (true) {
        system("clear");
        printf("Stock Market Tracker\n");
        printf("--------------------\n");
        for (int i = 0; i < num_companies; i++) {
            printf("%s (%s): $%.2f\n", companies[i].name, companies[i].symbol, companies[i].price);
        }
        printf("\n");
        add_history(random() % 100);
        print_history();
        sleep(1);
    }

    return 0;
}