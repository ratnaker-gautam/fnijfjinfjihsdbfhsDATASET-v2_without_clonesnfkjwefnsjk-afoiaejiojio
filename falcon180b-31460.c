//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPANIES 100
#define MAX_STOCK_PRICE_HISTORY 100

typedef struct {
    char name[50];
    float current_price;
    int stock_history_index;
    float stock_history[MAX_STOCK_PRICE_HISTORY];
} company;

void add_company(company* all_companies, int num_companies, char* new_company_name) {
    strcpy(all_companies[num_companies].name, new_company_name);
    all_companies[num_companies].current_price = 0;
    all_companies[num_companies].stock_history_index = 0;
}

void update_stock_price(company* all_companies, int company_index, float new_price) {
    all_companies[company_index].current_price = new_price;
    all_companies[company_index].stock_history[all_companies[company_index].stock_history_index] = new_price;
    all_companies[company_index].stock_history_index = (all_companies[company_index].stock_history_index + 1) % MAX_STOCK_PRICE_HISTORY;
}

void print_stock_history(company* all_companies, int company_index) {
    printf("Stock price history for %s:\n", all_companies[company_index].name);
    for (int i = 0; i < MAX_STOCK_PRICE_HISTORY; i++) {
        int history_index = (all_companies[company_index].stock_history_index - i + MAX_STOCK_PRICE_HISTORY) % MAX_STOCK_PRICE_HISTORY;
        printf("%f at %s\n", all_companies[company_index].stock_history[history_index], ctime(&history_index));
    }
}

int main() {
    company all_companies[MAX_COMPANIES];
    int num_companies = 0;

    add_company(all_companies, num_companies, "Apple");
    add_company(all_companies, num_companies, "Microsoft");
    add_company(all_companies, num_companies, "Amazon");

    while (1) {
        printf("Enter the name of the company to update the stock price for, or type 'history' to view the stock price history:\n");
        char input[50];
        scanf("%s", input);

        if (strcmp(input, "history") == 0) {
            printf("Enter the index of the company to view the stock price history for:\n");
            int company_index;
            scanf("%d", &company_index);
            if (company_index >= 0 && company_index < num_companies) {
                print_stock_history(all_companies, company_index);
            } else {
                printf("Invalid company index.\n");
            }
        } else {
            int company_index;
            for (company_index = 0; company_index < num_companies; company_index++) {
                if (strcmp(all_companies[company_index].name, input) == 0) {
                    printf("Enter the new stock price for %s:\n", all_companies[company_index].name);
                    float new_price;
                    scanf("%f", &new_price);
                    update_stock_price(all_companies, company_index, new_price);
                    break;
                }
            }

            if (company_index == num_companies) {
                printf("Company not found.\n");
            }
        }
    }

    return 0;
}