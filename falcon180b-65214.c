//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
    int category;
} Expense;

Expense expenses[MAX_EXPENSES];
char categories[MAX_CATEGORIES][MAX_NAME_LENGTH];
int num_categories;
int num_expenses;

void add_category() {
    char category_name[MAX_NAME_LENGTH];
    printf("Enter new category name: ");
    scanf("%s", category_name);

    for (int i = 0; i < num_categories; i++) {
        if (strcmp(category_name, categories[i]) == 0) {
            printf("Category already exists.\n");
            return;
        }
    }

    strcpy(categories[num_categories], category_name);
    num_categories++;
}

void add_expense() {
    char expense_name[MAX_NAME_LENGTH];
    int category;
    double amount;

    printf("Enter expense name: ");
    scanf("%s", expense_name);

    printf("Enter expense amount: ");
    scanf("%lf", &amount);

    printf("Enter expense category (0-9): ");
    scanf("%d", &category);

    strcpy(expenses[num_expenses].name, expense_name);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].category = category;

    num_expenses++;
}

void view_expenses() {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s - $%.2f - Category %d\n", expenses[i].name, expenses[i].amount, expenses[i].category);
    }
}

void view_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i]);
    }
}

int main() {
    printf("Expense Tracker\n");

    num_categories = 0;
    strcpy(categories[num_categories], "Food");
    num_categories++;
    strcpy(categories[num_categories], "Transportation");
    num_categories++;
    strcpy(categories[num_categories], "Housing");
    num_categories++;

    num_expenses = 0;

    int choice;
    while (1) {
        printf("\n1. Add expense\n2. View expenses\n3. Add category\n4. View categories\n5. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_expense();
            break;
        case 2:
            view_expenses();
            break;
        case 3:
            add_category();
            break;
        case 4:
            view_categories();
            break;
        case 5:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}