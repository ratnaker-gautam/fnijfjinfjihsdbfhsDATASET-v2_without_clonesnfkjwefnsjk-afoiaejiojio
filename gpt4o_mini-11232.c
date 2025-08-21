//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold financial records
typedef struct {
    char description[100];
    float amount;
    char category[50];
} Expense;

// Function declarations
void addExpense(Expense *expenses, int *count);
void displayExpenses(const Expense *expenses, int count);
void saveToFile(const Expense *expenses, int count);
void loadFromFile(Expense *expenses, int *count);

int main() {
    Expense expenses[100];
    int expenseCount = 0;
    int choice;
    
    printf("🌟 Welcome to the Personal Finance Planner 🌟\n");
    loadFromFile(expenses, &expenseCount);
    
    while (1) {
        printf("\n✦ Menu ✦\n");
        printf("1. Add Expense\n");
        printf("2. Display Expenses\n");
        printf("3. Save Expenses\n");
        printf("4. Load Expenses\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addExpense(expenses, &expenseCount);
                break;
            case 2:
                displayExpenses(expenses, expenseCount);
                break;
            case 3:
                saveToFile(expenses, expenseCount);
                break;
            case 4:
                loadFromFile(expenses, &expenseCount);
                break;
            case 5:
                printf("🌈 Thank you for using the Personal Finance Planner! Goodbye! 🌈\n");
                exit(0);
            default:
                printf("❌ Invalid choice, please try again! ❌\n");
        }
    }
    return 0;
}

void addExpense(Expense *expenses, int *count) {
    if (*count >= 100) {
        printf("📉 Can't add more expenses, maximum limit reached! 📉\n");
        return;
    }
    
    printf("Enter expense description: ");
    getchar(); // Clear newline character from input buffer
    fgets(expenses[*count].description, sizeof(expenses[*count].description), stdin);
    expenses[*count].description[strcspn(expenses[*count].description, "\n")] = 0; // Remove newline

    printf("Enter expense amount: ");
    scanf("%f", &expenses[*count].amount);

    printf("Enter expense category: ");
    getchar(); // Clear newline character from input buffer
    fgets(expenses[*count].category, sizeof(expenses[*count].category), stdin);
    expenses[*count].category[strcspn(expenses[*count].category, "\n")] = 0; // Remove newline

    (*count)++;
    printf("✅ Expense added successfully! ✅\n");
}

void displayExpenses(const Expense *expenses, int count) {
    if (count == 0) {
        printf("⚠️ No expenses to display! ⚠️\n");
        return;
    }
    
    printf("\n📊 Expense Report 📊\n");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - Amount: $%.2f, Category: %s\n", i + 1, expenses[i].description, expenses[i].amount, expenses[i].category);
    }
    printf("-----------------------------------------------------------\n");
}

void saveToFile(const Expense *expenses, int count) {
    FILE *file = fopen("expenses.txt", "w");
    if (!file) {
        printf("❌ Failed to open file for saving! ❌\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s;%f;%s\n", expenses[i].description, expenses[i].amount, expenses[i].category);
    }
    
    fclose(file);
    printf("📥 Expenses saved to expenses.txt successfully! 📥\n");
}

void loadFromFile(Expense *expenses, int *count) {
    FILE *file = fopen("expenses.txt", "r");
    if (!file) {
        printf("🗃️ No existing expenses found, starting fresh! 🗃️\n");
        return;
    }

    while (fscanf(file, "%99[^;];%f;%49[^\n]\n", expenses[*count].description, &expenses[*count].amount, expenses[*count].category) != EOF) {
        (*count)++;
    }

    fclose(file);
    printf("📂 Loaded %d expenses from expenses.txt successfully! 📂\n", *count);
}