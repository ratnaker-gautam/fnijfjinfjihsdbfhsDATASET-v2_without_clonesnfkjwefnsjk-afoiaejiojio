//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
    char category[MAX_NAME_LENGTH];
} Expense;

typedef struct {
    double totalIncome;
    double totalExpenses;
    Expense expenses[MAX_ENTRIES];
    int expenseCount;
} PersonalFinance;

void initializeFinance(PersonalFinance *finance) {
    finance->totalIncome = 0.0;
    finance->totalExpenses = 0.0;
    finance->expenseCount = 0;
}

void addIncome(PersonalFinance *finance, double income) {
    finance->totalIncome += income;
    printf("Income of %.2f added. Total Income: %.2f\n", income, finance->totalIncome);
}

void addExpense(PersonalFinance *finance, char *name, double amount, char *category) {
    if (finance->expenseCount < MAX_ENTRIES) {
        strcpy(finance->expenses[finance->expenseCount].name, name);
        finance->expenses[finance->expenseCount].amount = amount;
        strcpy(finance->expenses[finance->expenseCount].category, category);
        finance->totalExpenses += amount;
        finance->expenseCount++;
        printf("Expense '%s' of %.2f added under category '%s'. Total Expenses: %.2f\n",
               name, amount, category, finance->totalExpenses);
    } else {
        printf("Cannot add more expenses. Maximum limit reached!\n");
    }
}

void displaySummary(const PersonalFinance *finance) {
    printf("\n----- Personal Finance Summary -----\n");
    printf("Total Income: %.2f\n", finance->totalIncome);
    printf("Total Expenses: %.2f\n", finance->totalExpenses);
    printf("Balance: %.2f\n", finance->totalIncome - finance->totalExpenses);
    printf("-----------------------------------\n");
}

void displayExpenses(const PersonalFinance *finance) {
    printf("\n----- Expense Details -----\n");
    for (int i = 0; i < finance->expenseCount; i++) {
        printf("Expense Name: %s | Amount: %.2f | Category: %s\n",
               finance->expenses[i].name,
               finance->expenses[i].amount,
               finance->expenses[i].category);
    }
    printf("---------------------------\n");
}

void showMenu() {
    printf("----- Personal Finance Planner -----\n");
    printf("1. Add Income\n");
    printf("2. Add Expense\n");
    printf("3. Display Summary\n");
    printf("4. Display Expenses\n");
    printf("5. Exit\n");
    printf("-----------------------------------\n");
}

int main() {
    PersonalFinance finance;
    initializeFinance(&finance);
    int choice;
    char name[MAX_NAME_LENGTH];
    double amount;
    char category[MAX_NAME_LENGTH];

    while (1) {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter income amount: ");
                scanf("%lf", &amount);
                addIncome(&finance, amount);
                break;

            case 2:
                printf("Enter expense name: ");
                scanf("%s", name);
                printf("Enter expense amount: ");
                scanf("%lf", &amount);
                printf("Enter expense category: ");
                scanf("%s", category);
                addExpense(&finance, name, amount, category);
                break;

            case 3:
                displaySummary(&finance);
                break;

            case 4:
                displayExpenses(&finance);
                break;

            case 5:
                printf("Exiting the Personal Finance Planner. Goodbye!\n");
                exit(0);
                break;

            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}