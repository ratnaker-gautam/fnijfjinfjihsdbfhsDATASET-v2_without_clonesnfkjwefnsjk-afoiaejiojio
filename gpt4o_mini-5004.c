//GPT-4o-mini DATASET v1.0 Category: Expense Tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_DESC_LENGTH 50

typedef struct {
    char description[MAX_DESC_LENGTH];
    float amount;
    char date[11];  // Format: YYYY-MM-DD
} Expense;

void addExpense(Expense* expenses, int* count) {
    if (*count >= MAX_ENTRIES) {
        printf("Cannot add more expenses. Maximum limit reached.\n");
        return;
    }
    
    Expense newExpense;
    
    printf("Enter the description of the expense: ");
    getchar(); // to consume newline left by previous input
    fgets(newExpense.description, MAX_DESC_LENGTH, stdin);
    newExpense.description[strcspn(newExpense.description, "\n")] = 0; // remove newline
    
    printf("Enter the amount spent: ");
    scanf("%f", &newExpense.amount);
    
    printf("Enter the date (YYYY-MM-DD): ");
    getchar(); // to consume newline left by previous input
    fgets(newExpense.date, sizeof(newExpense.date), stdin);
    newExpense.date[strcspn(newExpense.date, "\n")] = 0; // remove newline
    
    expenses[*count] = newExpense;
    (*count)++;
    printf("Expense added successfully!\n");
}

void viewExpenses(Expense* expenses, int count) {
    if (count == 0) {
        printf("No expenses recorded.\n");
        return;
    }
    
    printf("\n--- Expense Report ---\n");
    printf("%-20s %-10s %-15s\n", "Description", "Amount", "Date");
    printf("------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-20s $%-9.2f %-15s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }
    printf("------------------------------\n");
}

float calculateTotal(Expense* expenses, int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += expenses[i].amount;
    }
    return total;
}

void saveToFile(Expense* expenses, int count) {
    FILE* file = fopen("expenses.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%.2f,%s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }
    
    fclose(file);
    printf("Expenses saved to 'expenses.txt'.\n");
}

void loadFromFile(Expense* expenses, int* count) {
    FILE* file = fopen("expenses.txt", "r");
    if (file == NULL) {
        printf("No previous expenses found.\n");
        return;
    }
    
    while (fscanf(file, "%49[^,],%f,%10[^\n]\n", expenses[*count].description, &expenses[*count].amount, expenses[*count].date) != EOF) {
        (*count)++;
    }
    
    fclose(file);
    printf("Expenses loaded successfully!\n");
}

int main() {
    Expense expenses[MAX_ENTRIES];
    int count = 0;
    int choice;

    loadFromFile(expenses, &count);

    do {
        printf("\n--- Expense Tracker ---\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Calculate Total Expenses\n");
        printf("4. Save Expenses\n");
        printf("5. Exit\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                addExpense(expenses, &count);
                break;
            case 2:
                viewExpenses(expenses, count);
                break;
            case 3: {
                float total = calculateTotal(expenses, count);
                printf("Total Expenses: $%.2f\n", total);
                break;
            }
            case 4:
                saveToFile(expenses, count);
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}