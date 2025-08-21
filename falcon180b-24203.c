//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char amount[MAX_AMOUNT_LENGTH];
} item_t;

int main() {
    int num_items = 0;
    item_t items[MAX_ITEMS];
    double total_expenses = 0.0;

    // Initialize the items array
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, "");
        strcpy(items[i].amount, "");
    }

    // Main loop
    while (1) {
        printf("\nExpense Tracker\n");
        printf("-----------------\n");
        printf("1. Add expense\n");
        printf("2. View expenses\n");
        printf("3. Calculate total expenses\n");
        printf("4. Exit\n");
        printf("\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter expense name: ");
            scanf("%s", items[num_items].name);
            printf("Enter expense amount: ");
            scanf("%s", items[num_items].amount);
            num_items++;
            break;

        case 2:
            printf("\nExpenses:\n");
            for (int i = 0; i < num_items; i++) {
                printf("%s - %s\n", items[i].name, items[i].amount);
            }
            break;

        case 3:
            for (int i = 0; i < num_items; i++) {
                total_expenses += atof(items[i].amount);
            }
            printf("\nTotal expenses: $%.2f\n", total_expenses);
            break;

        case 4:
            printf("\nExiting...\n");
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}