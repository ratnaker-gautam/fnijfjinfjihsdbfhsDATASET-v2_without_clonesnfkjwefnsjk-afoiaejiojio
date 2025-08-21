//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    int expenses[MAX_EXPENSES];
    int num_expenses;
} Category;

void category_init(Category* cat) {
    cat->num_expenses = 0;
    for (int i = 0; i < MAX_EXPENSES; i++) {
        cat->expenses[i] = 0;
    }
}

void category_add_expense(Category* cat, int amount) {
    cat->expenses[cat->num_expenses] = amount;
    cat->num_expenses++;
}

void category_print(Category* cat) {
    printf("Category: %s\n", cat->name);
    printf("Expenses: ");
    for (int i = 0; i < cat->num_expenses; i++) {
        printf("%d ", cat->expenses[i]);
    }
    printf("\n");
}

int main() {
    Category categories[MAX_CATEGORIES];
    category_init(categories);

    int choice;
    do {
        printf("Expense Tracker\n");
        printf("1. Add expense\n");
        printf("2. Print expenses\n");
        printf("3. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter category name: ");
                scanf("%s", categories[0].name);
                category_add_expense(categories, 50);
                break;
            case 2:
                printf("Expenses:\n");
                category_print(categories);
                break;
            case 3:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}