//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    float amount;
} Transaction;

typedef struct {
    char name[50];
    float budget;
    float spent;
} Category;

Transaction transactions[MAX_TRANSACTIONS];
Category categories[MAX_CATEGORIES];
int transactionCount = 0;
int categoryCount = 0;

void addCategory(char *name, float budget) {
    if (categoryCount >= MAX_CATEGORIES) {
        printf("Cannot add more categories.\n");
        return;
    }
    strncpy(categories[categoryCount].name, name, 50);
    categories[categoryCount].budget = budget;
    categories[categoryCount].spent = 0;
    categoryCount++;
}

void addTransaction(char *category, float amount) {
    if (transactionCount >= MAX_TRANSACTIONS) {
        printf("Cannot add more transactions.\n");
        return;
    }
    strncpy(transactions[transactionCount].name, category, 50);
    transactions[transactionCount].amount = amount;
    
    for (int i = 0; i < categoryCount; i++) {
        if (strcmp(categories[i].name, category) == 0) {
            categories[i].spent += amount;
            break;
        }
    }
    transactionCount++;
}

void displayCategories() {
    printf("\nCategories:\n");
    for (int i = 0; i < categoryCount; i++) {
        printf("%s: Budget = %.2f, Spent = %.2f\n", categories[i].name, categories[i].budget, categories[i].spent);
    }
}

void displayTransactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < transactionCount; i++) {
        printf("%s: Amount = %.2f\n", transactions[i].name, transactions[i].amount);
    }
}

void displaySummary() {
    printf("\nSummary:\n");
    float totalBudget = 0;
    float totalSpent = 0;
    
    for (int i = 0; i < categoryCount; i++) {
        totalBudget += categories[i].budget;
        totalSpent += categories[i].spent;
    }
    printf("Total Budget: %.2f\n", totalBudget);
    printf("Total Spent: %.2f\n", totalSpent);
}

void menu() {
    printf("Personal Finance Planner\n");
    printf("1. Add Category\n");
    printf("2. Add Transaction\n");
    printf("3. Display Categories\n");
    printf("4. Display Transactions\n");
    printf("5. Display Summary\n");
    printf("6. Exit\n");
}

int main() {
    int choice;
    char name[50];
    float budget, amount;

    addCategory("Food", 300);
    addCategory("Transport", 150);
    addCategory("Entertainment", 100);

    do {
        menu();
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter category name: ");
                scanf("%s", name);
                printf("Enter budget: ");
                scanf("%f", &budget);
                addCategory(name, budget);
                break;

            case 2:
                printf("Enter transaction category: ");
                scanf("%s", name);
                printf("Enter transaction amount: ");
                scanf("%f", &amount);
                addTransaction(name, amount);
                break;

            case 3:
                displayCategories();
                break;

            case 4:
                displayTransactions();
                break;

            case 5:
                displaySummary();
                break;

            case 6:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}