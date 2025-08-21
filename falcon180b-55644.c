//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORIES 20
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float amount;
    char category[MAX_NAME_LEN];
} Expense;

Expense expenses[MAX_EXPENSES];
int num_expenses;

char categories[MAX_CATEGORIES][MAX_NAME_LEN];
int num_categories;

void add_category() {
    char category[MAX_NAME_LEN];

    printf("Enter new category: ");
    scanf("%s", category);

    strcpy(categories[num_categories], category);
    num_categories++;
}

void add_expense() {
    char name[MAX_NAME_LEN];
    char category[MAX_NAME_LEN];
    float amount;

    printf("Enter expense name: ");
    scanf("%s", name);

    printf("Enter expense category: ");
    scanf("%s", category);

    printf("Enter expense amount: ");
    scanf("%f", &amount);

    strcpy(expenses[num_expenses].name, name);
    strcpy(expenses[num_expenses].category, category);
    expenses[num_expenses].amount = amount;

    num_expenses++;
}

void view_expenses() {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s - $%.2f - %s\n", expenses[i].name, expenses[i].amount, expenses[i].category);
    }
}

void view_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i]);
    }
}

int main() {
    num_categories = 0;
    strcpy(categories[0], "Food");
    strcpy(categories[1], "Housing");
    strcpy(categories[2], "Transportation");
    strcpy(categories[3], "Entertainment");

    num_expenses = 0;

    while (1) {
        printf("1. Add expense\n2. View expenses\n3. Add category\n4. View categories\n5. Exit\n");
        int choice;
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
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}