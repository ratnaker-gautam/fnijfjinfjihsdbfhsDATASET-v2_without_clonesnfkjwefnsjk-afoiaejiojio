//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define FILENAME "expenses.txt"

typedef struct {
    char description[50];
    float amount;
} Expense;

void addExpense(Expense expenses[], int *count);
void viewExpenses(Expense expenses[], int count);
void loadExpenses(Expense expenses[], int *count);
void saveExpenses(Expense expenses[], int count);
void deleteExpense(Expense expenses[], int *count);
void displayMenu();
void clearBuffer();

int main() {
    Expense expenses[MAX_ITEMS];
    int count = 0;
    int choice;

    loadExpenses(expenses, &count);

    do {
        displayMenu();
        scanf("%d", &choice);
        clearBuffer();
        
        switch (choice) {
            case 1:
                addExpense(expenses, &count);
                break;
            case 2:
                viewExpenses(expenses, count);
                break;
            case 3:
                deleteExpense(expenses, &count);
                break;
            case 4:
                saveExpenses(expenses, count);
                printf("Expenses saved successfully!\n");
                break;
            case 5:
                printf("Exiting the program... Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

void displayMenu() {
    printf("\nExpense Tracker Menu:\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Delete Expense\n");
    printf("4. Save Expenses\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

void addExpense(Expense expenses[], int *count) {
    if (*count >= MAX_ITEMS) {
        printf("Cannot add more expenses. Maximum limit reached.\n");
        return;
    }
    
    printf("Enter description: ");
    fgets(expenses[*count].description, sizeof(expenses[*count].description), stdin);
    
    printf("Enter amount: ");
    scanf("%f", &expenses[*count].amount);
    clearBuffer();

    (*count)++;
    printf("Expense added successfully!\n");
}

void viewExpenses(Expense expenses[], int count) {
    if (count == 0) {
        printf("No expenses logged.\n");
        return;
    }
    
    printf("\nExpenses:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, expenses[i].description, expenses[i].amount);
    }
}

void deleteExpense(Expense expenses[], int *count) {
    int index;
    
    printf("Enter the expense number to delete: ");
    scanf("%d", &index);
    clearBuffer();

    if (index < 1 || index > *count) {
        printf("Invalid expense number.\n");
        return;
    }
    
    for (int i = index - 1; i < *count - 1; i++) {
        expenses[i] = expenses[i + 1];
    }
    
    (*count)--;
    printf("Expense deleted successfully!\n");
}

void loadExpenses(Expense expenses[], int *count) {
    FILE *file = fopen(FILENAME, "r");
    if (file) {
        while (fscanf(file, "%49[^,],%f\n", expenses[*count].description, &expenses[*count].amount) == 2) {
            (*count)++;
        }
        fclose(file);
    }
}

void saveExpenses(Expense expenses[], int count) {
    FILE *file = fopen(FILENAME, "w");
    if (file) {
        for (int i = 0; i < count; i++) {
            fprintf(file, "%s,%.2f\n", expenses[i].description, expenses[i].amount);
        }
        fclose(file);
    } else {
        printf("Error saving expenses to file.\n");
    }
}

void clearBuffer() {
    while (getchar() != '\n');
}