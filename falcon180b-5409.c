//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    float amount;
    int category;
} expense;

typedef struct {
    char name[50];
    int num_expenses;
} category;

int main() {
    int i, j, choice;
    char input[100];
    float total_expenses = 0.0;
    expense expenses[MAX_EXPENSES];
    category categories[MAX_CATEGORIES];

    for (i = 0; i < MAX_CATEGORIES; i++) {
        strcpy(categories[i].name, "Category ");
        categories[i].num_expenses = 0;
    }

    while (1) {
        printf("\nExpense Tracker\n");
        printf("1. Add expense\n");
        printf("2. View expenses\n");
        printf("3. View categories\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter expense name: ");
            scanf("%s", input);
            printf("Enter expense amount: ");
            scanf("%f", &expenses[0].amount);
            printf("Enter expense category: ");
            scanf("%d", &expenses[0].category);

            for (i = 0; i < MAX_CATEGORIES; i++) {
                if (categories[i].num_expenses == 0) {
                    strcpy(categories[i].name, input);
                    categories[i].num_expenses++;
                }
            }

            printf("Expense added successfully\n");
            break;

        case 2:
            for (i = 0; i < MAX_EXPENSES; i++) {
                if (expenses[i].amount!= 0.0) {
                    printf("\nExpense %d:\n", i+1);
                    printf("Expense name: %s\n", expenses[i].name);
                    printf("Expense amount: %0.2f\n", expenses[i].amount);
                    printf("Expense category: %s\n", categories[expenses[i].category-1].name);
                    printf("\n");
                    total_expenses += expenses[i].amount;
                }
            }

            if (total_expenses == 0.0) {
                printf("No expenses found\n");
            } else {
                printf("\nTotal expenses: %0.2f\n", total_expenses);
            }

            break;

        case 3:
            printf("\nCategories:\n");
            for (i = 0; i < MAX_CATEGORIES; i++) {
                if (categories[i].num_expenses!= 0) {
                    printf("%s (%d expenses)\n", categories[i].name, categories[i].num_expenses);
                }
            }

            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}