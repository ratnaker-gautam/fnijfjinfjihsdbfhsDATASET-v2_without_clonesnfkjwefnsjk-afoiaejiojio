//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int count;
} Category;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int category;
    float amount;
} Expense;

Category categories[MAX_CATEGORIES];
Expense expenses[MAX_EXPENSES];
int num_categories = 0;
int num_expenses = 0;

void add_category() {
    char name[MAX_NAME_LENGTH];
    printf("Enter category name: ");
    scanf("%s", name);
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(name, categories[i].name) == 0) {
            printf("Category already exists.\n");
            return;
        }
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].count = 0;
    num_categories++;
}

void add_expense() {
    char name[MAX_NAME_LENGTH];
    int category;
    float amount;
    printf("Enter expense name: ");
    scanf("%s", name);
    printf("Enter category (1-%d): ", num_categories);
    scanf("%d", &category);
    printf("Enter amount: ");
    scanf("%f", &amount);
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].category = category;
    expenses[num_expenses].amount = amount;
    num_expenses++;
}

void display_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%d. %s (%d expenses)\n", i+1, categories[i].name, categories[i].count);
    }
}

void display_expenses() {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%d. %s ($%.2f) - %s\n", i+1, expenses[i].name, expenses[i].amount, categories[expenses[i].category].name);
    }
}

void main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        categories[i].name[0] = '\0';
    }
    for (int i = 0; i < MAX_EXPENSES; i++) {
        expenses[i].name[0] = '\0';
    }
    num_categories = 0;
    num_expenses = 0;
    while (1) {
        printf("\nExpense Tracker\n");
        printf("1. Add category\n");
        printf("2. Add expense\n");
        printf("3. Display categories\n");
        printf("4. Display expenses\n");
        printf("5. Exit\n");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_category();
                break;
            case 2:
                add_expense();
                break;
            case 3:
                display_categories();
                break;
            case 4:
                display_expenses();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
}