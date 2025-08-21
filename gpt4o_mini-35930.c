//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
    char category[MAX_NAME_LENGTH];
} Expense;

typedef struct {
    float income;
    Expense expenses[MAX_ITEMS];
    int expense_count;
} FinancePlanner;

void add_expense(FinancePlanner *planner) {
    if (planner->expense_count >= MAX_ITEMS) {
        printf("Cannot add more expenses, limit reached!\n");
        return;
    }
    Expense new_expense;
    printf("Enter expense name: ");
    fscanf(stdin, "%s", new_expense.name);
    printf("Enter amount: ");
    fscanf(stdin, "%f", &new_expense.amount);
    printf("Enter category: ");
    fscanf(stdin, "%s", new_expense.category);
    
    planner->expenses[planner->expense_count++] = new_expense;
    printf("Expense added: %s, Amount: %.2f, Category: %s\n", 
           new_expense.name, new_expense.amount, new_expense.category);
}

void display_expenses(FinancePlanner *planner) {
    printf("\n--- Expenses ---\n");
    for (int i = 0; i < planner->expense_count; i++) {
        printf("Expense %d: %s, Amount: %.2f, Category: %s\n", 
               i + 1, planner->expenses[i].name, 
               planner->expenses[i].amount, 
               planner->expenses[i].category);
    }
}

void edit_expense(FinancePlanner *planner) {
    int index;
    printf("Enter the expense number to edit (1-%d): ", planner->expense_count);
    fscanf(stdin, "%d", &index);
    index -= 1; // Adjust for zero-based index
    
    if (index < 0 || index >= planner->expense_count) {
        printf("Invalid expense number!\n");
        return;
    }
    
    printf("Editing expense: %s, Amount: %.2f, Category: %s\n", 
           planner->expenses[index].name,
           planner->expenses[index].amount,
           planner->expenses[index].category);
    
    printf("Enter new name (or press enter to keep the same): ");
    char new_name[MAX_NAME_LENGTH];
    fscanf(stdin, "%s", new_name);
    if (strcmp(new_name, "") != 0) {
        strcpy(planner->expenses[index].name, new_name);
    }

    float new_amount;
    printf("Enter new amount (or 0 to keep the same): ");
    fscanf(stdin, "%f", &new_amount);
    if (new_amount != 0) {
        planner->expenses[index].amount = new_amount;
    }

    printf("Enter new category (or press enter to keep the same): ");
    char new_category[MAX_NAME_LENGTH];
    fscanf(stdin, "%s", new_category);
    if (strcmp(new_category, "") != 0) {
        strcpy(planner->expenses[index].category, new_category);
    }

    printf("Expense updated: %s, Amount: %.2f, Category: %s\n", 
           planner->expenses[index].name, 
           planner->expenses[index].amount, 
           planner->expenses[index].category);
}

void calculate_budget(FinancePlanner *planner) {
    float total_expenses = 0;
    for (int i = 0; i < planner->expense_count; i++) {
        total_expenses += planner->expenses[i].amount;
    }

    printf("\n--- Budget Summary ---\n");
    printf("Total Income: %.2f\n", planner->income);
    printf("Total Expenses: %.2f\n", total_expenses);
    printf("Remaining Balance: %.2f\n", planner->income - total_expenses);
}

int main() {
    FinancePlanner planner;
    planner.expense_count = 0;

    printf("Enter your total monthly income: ");
    fscanf(stdin, "%f", &planner.income);

    int choice;
    do {
        printf("\n--- Personal Finance Planner ---\n");
        printf("1. Add Expense\n");
        printf("2. Display Expenses\n");
        printf("3. Edit Expense\n");
        printf("4. Calculate Budget\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        fscanf(stdin, "%d", &choice);

        switch (choice) {
            case 1:
                add_expense(&planner);
                break;
            case 2:
                display_expenses(&planner);
                break;
            case 3:
                edit_expense(&planner);
                break;
            case 4:
                calculate_budget(&planner);
                break;
            case 5:
                printf("Exiting the planner. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    } while (choice != 5);

    return 0;
}