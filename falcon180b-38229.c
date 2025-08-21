//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUDGET_ITEMS 100

typedef struct {
    char name[50];
    float amount;
} budget_item_t;

budget_item_t budget[MAX_BUDGET_ITEMS];
int num_budget_items = 0;

void add_budget_item() {
    if (num_budget_items >= MAX_BUDGET_ITEMS) {
        printf("Error: Maximum number of budget items reached.\n");
        return;
    }

    printf("Enter budget item name: ");
    scanf("%s", budget[num_budget_items].name);

    printf("Enter budget item amount: ");
    scanf("%f", &budget[num_budget_items].amount);

    num_budget_items++;
}

void display_budget() {
    printf("\nBudget:\n");
    printf("----------------------------------------------------\n");
    printf("Name       | Amount\n");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < num_budget_items; i++) {
        printf("%-40s $%.2f\n", budget[i].name, budget[i].amount);
    }

    printf("----------------------------------------------------\n");
}

void main() {
    int choice;

    do {
        printf("\nPersonal Finance Planner\n");
        printf("1. Add budget item\n");
        printf("2. Display budget\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_budget_item();
            break;
        case 2:
            display_budget();
            break;
        case 3:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}