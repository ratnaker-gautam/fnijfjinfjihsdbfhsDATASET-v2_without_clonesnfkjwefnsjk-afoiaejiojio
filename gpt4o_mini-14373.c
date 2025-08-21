//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 100
#define NAME_SIZE 50

typedef struct {
    char name[NAME_SIZE];
    float price;
    float change;
    float percentage_change;
} Company;

void initialize_companies(Company companies[], int count);
void display_company_info(const Company *companies, int count);
void update_stock_prices(Company companies[], int count);
void sort_companies(Company companies[], int count);
void display_menu();
void execute_choice(int choice, Company companies[], int count);

int main() {
    Company companies[MAX_COMPANIES];
    int company_count = 5; // For example purposes
    int choice;

    // Initialize company data
    initialize_companies(companies, company_count);

    do {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice != 5) {
            execute_choice(choice, companies, company_count);
        }
    } while (choice != 5);

    printf("Exiting the stock market tracker. Have a great day!\n");
    return 0;
}

void initialize_companies(Company companies[], int count) {
    strcpy(companies[0].name, "Tech Innovators Inc.");
    companies[0].price = 150.75;
    
    strcpy(companies[1].name, "Green Energy Corp.");
    companies[1].price = 89.50;
    
    strcpy(companies[2].name, "Health Solutions Ltd.");
    companies[2].price = 112.60;
    
    strcpy(companies[3].name, "Finance Partners LLC");
    companies[3].price = 75.30;
    
    strcpy(companies[4].name, "Automotive Industries");
    companies[4].price = 145.20;

    for (int i = 0; i < count; i++) {
        companies[i].change = ((rand() % 200) - 100) / 10.0; // Random change between -10.0 and +10.0
        companies[i].percentage_change = (companies[i].change / companies[i].price) * 100;
    }
}

void display_company_info(const Company *companies, int count) {
    printf("\nCompany Stock Information:\n");
    printf("------------------------------------------------\n");
    printf("%-30s %-10s %-10s %-15s\n", "Company Name", "Price", "Change", "% Change");
    printf("------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-30s $%-9.2f $%-9.2f %-15.2f\n", companies[i].name, companies[i].price, companies[i].change, companies[i].percentage_change);
    }
}

void update_stock_prices(Company companies[], int count) {
    for (int i = 0; i < count; i++) {
        float random_change = ((rand() % 200) - 100) / 10.0; // Random change between -10 and +10
        companies[i].price += random_change;
        companies[i].change = random_change;
        companies[i].percentage_change = (companies[i].change / (companies[i].price - random_change)) * 100;
    }
    printf("\nStock prices updated.\n");
}

void sort_companies(Company companies[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (companies[j].price > companies[j + 1].price) {
                Company temp = companies[j];
                companies[j] = companies[j + 1];
                companies[j + 1] = temp;
            }
        }
    }
    printf("\nCompanies sorted by stock price.\n");
}

void display_menu() {
    printf("\n----- Stock Market Tracker Menu -----\n");
    printf("1. Display Company Info\n");
    printf("2. Update Stock Prices\n");
    printf("3. Sort Companies by Price\n");
    printf("4. Show All Companies\n");
    printf("5. Exit\n");
    printf("--------------------------------------\n");
}

void execute_choice(int choice, Company companies[], int count) {
    switch (choice) {
        case 1:
            display_company_info(companies, count);
            break;
        case 2:
            update_stock_prices(companies, count);
            break;
        case 3:
            sort_companies(companies, count);
            break;
        case 4:
            display_company_info(companies, count);
            break;
        default:
            printf("Invalid choice. Please try again.\n");
    }
}