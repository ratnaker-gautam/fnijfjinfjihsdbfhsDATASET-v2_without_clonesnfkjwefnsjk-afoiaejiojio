//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Function to add an expense
void addExpense(char* description, float amount) {
    printf("Enter the date for this expense (YYYY-MM-DD): ");
    char date[11];
    scanf("%s", date);

    FILE* expensesFile = fopen("expenses.txt", "a");
    if (expensesFile == NULL) {
        printf("Error: could not open expenses file.\n");
        exit(1);
    }

    fprintf(expensesFile, "%s,%s,%.2f\n", date, description, amount);
    fclose(expensesFile);

    printf("Expense added successfully.\n");
}

// Function to display expenses
void displayExpenses() {
    FILE* expensesFile = fopen("expenses.txt", "r");
    if (expensesFile == NULL) {
        printf("No expenses found.\n");
        return;
    }

    char date[11];
    char description[51];
    float amount;

    while (fscanf(expensesFile, "%s,%s,%f", date, description, &amount)!= EOF) {
        printf("%s - %s: $%.2f\n", date, description, amount);
    }

    fclose(expensesFile);
}

// Function to calculate total expenses
float calculateTotalExpenses() {
    FILE* expensesFile = fopen("expenses.txt", "r");
    if (expensesFile == NULL) {
        printf("No expenses found.\n");
        return 0;
    }

    float totalExpenses = 0;

    char date[11];
    char description[51];
    float amount;

    while (fscanf(expensesFile, "%s,%s,%f", date, description, &amount)!= EOF) {
        totalExpenses += amount;
    }

    fclose(expensesFile);

    return totalExpenses;
}

int main() {
    char choice;

    do {
        printf("\n");
        printf("A - Add expense\n");
        printf("D - Display expenses\n");
        printf("T - Calculate total expenses\n");
        printf("Q - Quit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case 'A':
                addExpense("Food", 10.50);
                break;
            case 'D':
                displayExpenses();
                break;
            case 'T':
                float total = calculateTotalExpenses();
                printf("Total expenses: $%.2f\n", total);
                break;
            case 'Q':
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }

        printf("\n");
    } while (choice!= 'Q');

    return 0;
}