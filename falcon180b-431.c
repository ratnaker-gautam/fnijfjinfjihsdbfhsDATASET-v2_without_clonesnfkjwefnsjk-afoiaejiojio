//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 100
#define MAX_EXPENSES 1000
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
    int category;
} Expense;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_expenses;
    Expense expenses[MAX_EXPENSES];
} Category;

int main() {
    int num_categories = 0;
    Category categories[MAX_CATEGORIES];

    char input[MAX_NAME_LENGTH];
    while (1) {
        printf("Enter a category name (or type 'done' to finish): ");
        scanf("%s", input);

        if (strcmp(input, "done") == 0) {
            break;
        }

        for (int i = 0; i < num_categories; i++) {
            if (strcmp(categories[i].name, input) == 0) {
                printf("Category already exists.\n");
                continue;
            }
        }

        strcpy(categories[num_categories].name, input);
        num_categories++;
    }

    int category_index = 0;
    while (1) {
        printf("Enter a category to add an expense to (or type 'done' to finish): ");
        scanf("%s", input);

        if (strcmp(input, "done") == 0) {
            break;
        }

        for (int i = 0; i < num_categories; i++) {
            if (strcmp(categories[i].name, input) == 0) {
                category_index = i;
                break;
            }
        }

        if (category_index == -1) {
            printf("Category not found.\n");
            continue;
        }

        printf("Enter an expense name: ");
        scanf("%s", input);

        printf("Enter an expense amount: ");
        scanf("%lf", &categories[category_index].expenses[categories[category_index].num_expenses].amount);

        strcpy(categories[category_index].expenses[categories[category_index].num_expenses].name, input);
        categories[category_index].num_expenses++;
    }

    for (int i = 0; i < num_categories; i++) {
        printf("Category: %s\n", categories[i].name);
        for (int j = 0; j < categories[i].num_expenses; j++) {
            printf(" - %s: $%.2f\n", categories[i].expenses[j].name, categories[i].expenses[j].amount);
        }
    }

    return 0;
}