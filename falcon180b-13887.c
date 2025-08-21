//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for an expense
typedef struct {
    char category[50];
    char description[100];
    double amount;
    time_t date;
} Expense;

// Function to add an expense
void add_expense(Expense* expenses, int* num_expenses) {
    printf("Enter expense category: ");
    scanf("%s", expenses[*num_expenses].category);
    printf("Enter expense description: ");
    scanf("%s", expenses[*num_expenses].description);
    printf("Enter expense amount: $");
    scanf("%lf", &expenses[*num_expenses].amount);
    time_t now = time(NULL);
    expenses[*num_expenses].date = now;
    (*num_expenses)++;
}

// Function to print expenses
void print_expenses(Expense* expenses, int num_expenses) {
    for (int i = 0; i < num_expenses; i++) {
        printf("\nCategory: %s\nDescription: %s\nAmount: $%.2f\nDate: %s", expenses[i].category, expenses[i].description, expenses[i].amount, ctime(&expenses[i].date));
    }
}

// Function to sort expenses by date
void sort_expenses(Expense* expenses, int num_expenses) {
    for (int i = 0; i < num_expenses - 1; i++) {
        for (int j = i + 1; j < num_expenses; j++) {
            if (expenses[i].date > expenses[j].date) {
                Expense temp = expenses[i];
                expenses[i] = expenses[j];
                expenses[j] = temp;
            }
        }
    }
}

int main() {
    Expense expenses[100];
    int num_expenses = 0;
    printf("Welcome to the Expense Tracker!\n");
    while (1) {
        printf("\nChoose an option:\n1. Add expense\n2. Print expenses\n3. Sort expenses by date\n4. Exit\n");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_expense(expenses, &num_expenses);
                break;
            case 2:
                print_expenses(expenses, num_expenses);
                break;
            case 3:
                sort_expenses(expenses, num_expenses);
                printf("\nExpenses sorted by date:\n");
                print_expenses(expenses, num_expenses);
                break;
            case 4:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}