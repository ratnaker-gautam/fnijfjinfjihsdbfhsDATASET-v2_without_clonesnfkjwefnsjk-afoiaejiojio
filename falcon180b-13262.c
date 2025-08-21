//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

struct expense {
    char category[50];
    char description[100];
    double amount;
    time_t date;
};

void add_expense(struct expense *expenses, int *num_expenses) {
    printf("Enter category: ");
    scanf("%s", expenses[*num_expenses].category);
    printf("Enter description: ");
    scanf("%s", expenses[*num_expenses].description);
    printf("Enter amount: ");
    scanf("%lf", &expenses[*num_expenses].amount);
    expenses[*num_expenses].date = time(NULL);
    (*num_expenses)++;
}

void display_expenses(struct expense *expenses, int num_expenses) {
    printf("Category\tDescription\tAmount\tDate\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%s\t%.2lf\t%s\n", expenses[i].category, expenses[i].description, expenses[i].amount, ctime(&expenses[i].date));
    }
}

void sort_expenses(struct expense *expenses, int num_expenses, int (*compare)(const void *, const void *)) {
    qsort(expenses, num_expenses, sizeof(struct expense), compare);
}

int compare_date(const void *a, const void *b) {
    struct expense *e1 = (struct expense *)a;
    struct expense *e2 = (struct expense *)b;
    return difftime(e2->date, e1->date);
}

int compare_category(const void *a, const void *b) {
    struct expense *e1 = (struct expense *)a;
    struct expense *e2 = (struct expense *)b;
    return strcmp(e1->category, e2->category);
}

int main() {
    struct expense expenses[MAX_EXPENSES];
    int num_expenses = 0;

    while (num_expenses < MAX_EXPENSES) {
        printf("1. Add expense\n2. Display expenses\n3. Sort expenses by date\n4. Sort expenses by category\n5. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_expense(expenses, &num_expenses);
                break;
            case 2:
                display_expenses(expenses, num_expenses);
                break;
            case 3:
                sort_expenses(expenses, num_expenses, compare_date);
                display_expenses(expenses, num_expenses);
                break;
            case 4:
                sort_expenses(expenses, num_expenses, compare_category);
                display_expenses(expenses, num_expenses);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}