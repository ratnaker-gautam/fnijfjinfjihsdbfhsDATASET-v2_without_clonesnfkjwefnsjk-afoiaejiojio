//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float amount;
    char date[11];  // Format: YYYY-MM-DD
} Expense;

typedef struct {
    float totalIncome;
    float totalExpenses;
    float balance;
    Expense expenses[MAX_ENTRIES];
    int expenseCount;
} PersonalFinance;

void initializeFinance(PersonalFinance* pf) {
    pf->totalIncome = 0;
    pf->totalExpenses = 0;
    pf->balance = 0;
    pf->expenseCount = 0;
}

void addIncome(PersonalFinance* pf, float income) {
    pf->totalIncome += income;
    pf->balance += income;
    printf("Added income: $%.2f\n", income);
}

void addExpense(PersonalFinance* pf, const char* name, float amount, const char* date) {
    if (pf->expenseCount >= MAX_ENTRIES) {
        printf("Expense list is full! Cannot add more entries.\n");
        return;
    }

    strcpy(pf->expenses[pf->expenseCount].name, name);
    pf->expenses[pf->expenseCount].amount = amount;
    strcpy(pf->expenses[pf->expenseCount].date, date);

    pf->totalExpenses += amount;
    pf->balance -= amount;
    pf->expenseCount++;

    printf("Added expense: %s - $%.2f on %s\n", name, amount, date);
}

void viewSummary(PersonalFinance* pf) {
    printf("\n--- Financial Summary ---\n");
    printf("Total Income: $%.2f\n", pf->totalIncome);
    printf("Total Expenses: $%.2f\n", pf->totalExpenses);
    printf("Current Balance: $%.2f\n", pf->balance);
    printf("-------------------------\n");
}

void viewExpenses(PersonalFinance* pf) {
    printf("\n--- Expense List ---\n");
    for (int i = 0; i < pf->expenseCount; i++) {
        printf("%d. %s - $%.2f on %s\n",
               i + 1,
               pf->expenses[i].name,
               pf->expenses[i].amount,
               pf->expenses[i].date);
    }
    printf("---------------------\n");
}

void menu() {
    printf("\n--- Personal Finance Planner ---\n");
    printf("1. Add Income\n");
    printf("2. Add Expense\n");
    printf("3. View Summary\n");
    printf("4. View Expenses\n");
    printf("5. Exit\n");
    printf("Select an option: ");
}

int main() {
    PersonalFinance pf;
    initializeFinance(&pf);
    int choice;
    char name[NAME_LENGTH];
    float amount;
    char date[11];

    while (1) {
        menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter income amount: ");
                scanf("%f", &amount);
                addIncome(&pf, amount);
                break;
            case 2:
                printf("Enter expense name: ");
                scanf(" %[^\n]", name);  // to read string with spaces
                printf("Enter expense amount: ");
                scanf("%f", &amount);
                printf("Enter expense date (YYYY-MM-DD): ");
                scanf("%s", date);
                addExpense(&pf, name, amount, date);
                break;
            case 3:
                viewSummary(&pf);
                break;
            case 4:
                viewExpenses(&pf);
                break;
            case 5:
                printf("Exiting the personal finance planner. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}