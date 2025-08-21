//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX_EXPENSES 100

struct expense {
    char description[50];
    float amount;
    int date;
};

void add_expense(struct expense expenses[], int size, char *description, float amount, int date) {
    if (size >= MAX_EXPENSES) {
        printf("Error: Expense tracker is full.\n");
        return;
    }

    strcpy(expenses[size].description, description);
    expenses[size].amount = amount;
    expenses[size].date = date;

    printf("Expense added successfully.\n");
}

void view_expenses(struct expense expenses[], int size) {
    printf("Expense Tracker\n");
    printf("-----------------\n");

    for (int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f - %d\n", i+1, expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

int main() {
    struct expense expenses[MAX_EXPENSES];
    int size = 0;

    while (1) {
        printf("\n");
        printf("1. Add expense\n");
        printf("2. View expenses\n");
        printf("3. Exit\n");
        printf("\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char description[50];
                float amount;
                int date;

                printf("Enter expense description: ");
                scanf("%s", description);

                printf("Enter expense amount: ");
                scanf("%f", &amount);

                printf("Enter expense date (YYYY-MM-DD): ");
                scanf("%d", &date);

                add_expense(expenses, size, description, amount, date);
                break;

            case 2:
                view_expenses(expenses, size);
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}