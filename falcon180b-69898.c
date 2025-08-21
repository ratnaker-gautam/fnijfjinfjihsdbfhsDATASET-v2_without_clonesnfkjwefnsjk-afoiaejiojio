//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100
#define MAX_CATEGORY_NAME_LENGTH 50
#define MAX_EXPENSE_NAME_LENGTH 100

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    float totalExpenses;
} Category;

typedef struct {
    char name[MAX_EXPENSE_NAME_LENGTH];
    float amount;
    int categoryIndex;
} Expense;

int main() {
    char input[100];
    Category categories[MAX_CATEGORIES];
    Expense expenses[MAX_EXPENSES];
    int numCategories = 0;
    int numExpenses = 0;
    int categoryIndex;

    // Initialize categories
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        categories[i].totalExpenses = 0;
    }

    // Read categories from file
    FILE *fp = fopen("categories.txt", "r");
    if (fp!= NULL) {
        while (fscanf(fp, "%s", input)!= EOF) {
            strcpy(categories[numCategories].name, input);
            numCategories++;
        }
        fclose(fp);
    }

    // Get user input for expenses
    while (numExpenses < MAX_EXPENSES) {
        printf("Enter expense name: ");
        fgets(input, 100, stdin);
        strtok(input, "\n");
        printf("Enter expense amount: ");
        scanf("%f", &expenses[numExpenses].amount);
        printf("Enter expense category (0-9): ");
        scanf("%d", &expenses[numExpenses].categoryIndex);
        strcpy(expenses[numExpenses].name, input);
        numExpenses++;
    }

    // Calculate total expenses for each category
    for (int i = 0; i < numExpenses; i++) {
        categoryIndex = expenses[i].categoryIndex;
        categories[categoryIndex].totalExpenses += expenses[i].amount;
    }

    // Print results
    printf("Category\tTotal Expenses\n");
    for (int i = 0; i < numCategories; i++) {
        printf("%s\t%.2f\n", categories[i].name, categories[i].totalExpenses);
    }

    return 0;
}