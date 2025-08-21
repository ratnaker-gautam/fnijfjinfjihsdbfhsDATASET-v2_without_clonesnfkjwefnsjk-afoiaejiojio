//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: complete
#include <stdio.h>
#include <stdlib.h>

// Define the structure for an expense
typedef struct {
    char category[50];
    float amount;
    char date[20];
} Expense;

// Function to add an expense
void addExpense(Expense expenses[], int size, int *count) {
    printf("Enter category: ");
    scanf("%s", expenses[*count].category);
    printf("Enter amount: ");
    scanf("%f", &expenses[*count].amount);
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", expenses[*count].date);
    (*count)++;
}

// Function to display all expenses
void displayExpenses(Expense expenses[], int size, int count) {
    printf("\nExpenses:\n");
    printf("Category\tAmount\tDate\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%.2f\t%s\n", expenses[i].category, expenses[i].amount, expenses[i].date);
    }
}

// Function to search for an expense by category
int searchExpense(Expense expenses[], int size, char category[]) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (strcmp(expenses[i].category, category) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to calculate total expenses by category
float calculateTotalExpenses(Expense expenses[], int size, char category[]) {
    int count = 0;
    float total = 0.0;
    for (int i = 0; i < size; i++) {
        if (strcmp(expenses[i].category, category) == 0) {
            total += expenses[i].amount;
            count++;
        }
    }
    return total / count;
}

int main() {
    int size = 100;
    Expense expenses[size];
    int count = 0;

    // Initialize the expenses array
    for (int i = 0; i < size; i++) {
        expenses[i].category[0] = '\0';
        expenses[i].amount = 0.0;
        expenses[i].date[0] = '\0';
    }

    while (count < size) {
        printf("\nEnter 1 to add an expense or 2 to display expenses: ");
        int choice;
        scanf("%d", &choice);

        if (choice == 1) {
            addExpense(expenses, size, &count);
        } else if (choice == 2) {
            displayExpenses(expenses, size, count);
        } else {
            printf("\nInvalid choice. Please try again.\n");
        }
    }

    return 0;
}