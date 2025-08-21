//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    float amount;
} Expense;

typedef struct {
    char name[50];
    float budget;
    Expense expenses[MAX_EXPENSES];
    int expenseCount;
} Category;

void initCategory(Category *category, const char *name, float budget) {
    strncpy(category->name, name, 50);
    category->budget = budget;
    category->expenseCount = 0;
}

void addExpense(Category *category, const char *name, float amount) {
    if (category->expenseCount < MAX_EXPENSES) {
        strncpy(category->expenses[category->expenseCount].name, name, 50);
        category->expenses[category->expenseCount].amount = amount;
        category->expenseCount++;
    } else {
        printf("Expense limit reached for category: %s\n", category->name);
    }
}

float calculateTotalExpenses(const Category *category) {
    float total = 0.0;
    for (int i = 0; i < category->expenseCount; i++) {
        total += category->expenses[i].amount;
    }
    return total;
}

void displayCategory(const Category *category) {
    printf("Category: %s\n", category->name);
    printf("Budget: $%.2f\n", category->budget);
    printf("Expenses:\n");
    for (int i = 0; i < category->expenseCount; i++) {
        printf("  %s: $%.2f\n", category->expenses[i].name, category->expenses[i].amount);
    }
    printf("Total Expenses: $%.2f\n", calculateTotalExpenses(category));
    printf("Remaining Budget: $%.2f\n", category->budget - calculateTotalExpenses(category));
}

void inputCategory(Category *category) {
    char name[50];
    float budget;

    printf("Enter category name: ");
    scanf("%s", name);
    printf("Enter category budget: ");
    scanf("%f", &budget);

    initCategory(category, name, budget);
}

void inputExpense(Category *category) {
    char name[50];
    float amount;

    if (category->expenseCount >= MAX_EXPENSES) {
        printf("Expense limit reached for category: %s\n", category->name);
        return;
    }

    printf("Enter expense name: ");
    scanf("%s", name);
    printf("Enter expense amount: ");
    scanf("%f", &amount);

    addExpense(category, name, amount);
}

void financialOverview(const Category categories[], int count) {
    float grandTotalBudget = 0.0;
    float grandTotalExpenses = 0.0;

    for (int i = 0; i < count; i++) {
        grandTotalBudget += categories[i].budget;
        grandTotalExpenses += calculateTotalExpenses(&categories[i]);
    }

    printf("Financial Overview:\n");
    printf("Total Budget: $%.2f\n", grandTotalBudget);
    printf("Total Expenses: $%.2f\n", grandTotalExpenses);
    printf("Total Remaining Budget: $%.2f\n", grandTotalBudget - grandTotalExpenses);
}

int main() {
    Category categories[MAX_CATEGORIES];
    int categoryCount = 0;
    int choice;

    while (1) {
        printf("\nPersonal Finance Planner\n");
        printf("1. Add Category\n");
        printf("2. Add Expense to Category\n");
        printf("3. Display Category\n");
        printf("4. Financial Overview\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (categoryCount < MAX_CATEGORIES) {
                    inputCategory(&categories[categoryCount]);
                    categoryCount++;
                } else {
                    printf("Category limit reached.\n");
                }
                break;
            case 2:
                printf("Select category index (0-%d): ", categoryCount - 1);
                int catIndex;
                scanf("%d", &catIndex);
                if (catIndex >= 0 && catIndex < categoryCount) {
                    inputExpense(&categories[catIndex]);
                } else {
                    printf("Invalid category index.\n");
                }
                break;
            case 3:
                printf("Select category index (0-%d): ", categoryCount - 1);
                scanf("%d", &catIndex);
                if (catIndex >= 0 && catIndex < categoryCount) {
                    displayCategory(&categories[catIndex]);
                } else {
                    printf("Invalid category index.\n");
                }
                break;
            case 4:
                financialOverview(categories, categoryCount);
                break;
            case 5:
                printf("Exiting the planner.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}