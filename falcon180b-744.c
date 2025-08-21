//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORIES 10
#define MAX_CATEGORY_NAME_LENGTH 20
#define MAX_EXPENSE_NAME_LENGTH 50

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    int expenses[MAX_EXPENSES];
} Category;

typedef struct {
    char name[MAX_EXPENSE_NAME_LENGTH];
    int amount;
    char category[MAX_CATEGORY_NAME_LENGTH];
} Expense;

int main() {
    time_t now = time(NULL);
    struct tm *local_time = localtime(&now);
    char date[20];
    strftime(date, 20, "%m/%d/%Y", local_time);

    // Initialize categories
    Category categories[MAX_CATEGORIES];
    strcpy(categories[0].name, "Food");
    strcpy(categories[1].name, "Transportation");
    strcpy(categories[2].name, "Entertainment");

    // Initialize expenses
    Expense expenses[MAX_EXPENSES];
    int num_expenses = 0;

    // Main loop
    while (1) {
        printf("Enter expense name: ");
        scanf("%s", expenses[num_expenses].name);
        printf("Enter amount: ");
        scanf("%d", &expenses[num_expenses].amount);
        printf("Enter category: ");
        scanf("%s", expenses[num_expenses].category);

        // Add expense to category
        int i;
        for (i = 0; i < MAX_CATEGORIES; i++) {
            if (strcmp(expenses[num_expenses].category, categories[i].name) == 0) {
                categories[i].expenses[num_expenses] = expenses[num_expenses].amount;
                break;
            }
        }

        num_expenses++;
        if (num_expenses >= MAX_EXPENSES) {
            printf("Maximum number of expenses reached. Exiting...\n");
            break;
        }
    }

    // Print report
    printf("\nExpense Report for %s\n\n", date);
    printf("Category\tTotal Expenses\n");
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        if (categories[i].expenses[0]!= 0) {
            printf("%s\t\t$%.2f\n", categories[i].name, categories[i].expenses[0]);
        }
    }

    return 0;
}