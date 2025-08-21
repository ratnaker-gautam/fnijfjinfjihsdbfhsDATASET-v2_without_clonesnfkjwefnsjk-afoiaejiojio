//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUDGET_CATEGORIES 10
#define MAX_BUDGET_ITEMS 100

typedef struct {
    char name[50];
    float amount;
} BudgetItem;

typedef struct {
    char name[50];
    BudgetItem items[MAX_BUDGET_ITEMS];
    int numItems;
} BudgetCategory;

void addBudgetItem(BudgetCategory* category, char* name, float amount) {
    if (category->numItems >= MAX_BUDGET_ITEMS) {
        printf("Error: Category '%s' is full.\n", category->name);
        return;
    }

    strcpy(category->items[category->numItems].name, name);
    category->items[category->numItems].amount = amount;
    category->numItems++;
}

void printBudgetCategory(BudgetCategory* category) {
    printf("Category: %s\n", category->name);
    for (int i = 0; i < category->numItems; i++) {
        printf("Item: %s - $%.2f\n", category->items[i].name, category->items[i].amount);
    }
}

void main() {
    BudgetCategory budget[MAX_BUDGET_CATEGORIES];

    for (int i = 0; i < MAX_BUDGET_CATEGORIES; i++) {
        strcpy(budget[i].name, "Category ");
        sprintf(&budget[i].name[9], "%d", i + 1);
        budget[i].numItems = 0;
    }

    int choice;
    do {
        printf("\nPersonal Finance Planner\n");
        printf("1. Add item to category\n");
        printf("2. Print category\n");
        printf("3. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter category number: ");
            scanf("%d", &choice);
            printf("Enter item name: ");
            char name[50];
            scanf("%s", name);
            printf("Enter item amount: ");
            float amount;
            scanf("%f", &amount);
            addBudgetItem(&budget[choice - 1], name, amount);
            break;

        case 2:
            printf("Enter category number: ");
            scanf("%d", &choice);
            printBudgetCategory(&budget[choice - 1]);
            break;

        case 3:
            printf("Thank you for using Personal Finance Planner!\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);
}