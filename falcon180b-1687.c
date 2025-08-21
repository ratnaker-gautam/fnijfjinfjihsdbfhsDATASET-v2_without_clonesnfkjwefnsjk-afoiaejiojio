//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

typedef struct expense {
    char category[50];
    char description[100];
    double amount;
} Expense;

Expense expenses[MAX_EXPENSES];
char categories[MAX_CATEGORIES][50];
int num_categories;

void add_expense(Expense* e) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i], e->category) == 0) {
            break;
        }
    }
    if (i == num_categories) {
        strcpy(categories[num_categories], e->category);
        num_categories++;
    }
    int j;
    for (j = 0; j < MAX_EXPENSES; j++) {
        if (expenses[j].category[0] == '\0') {
            strcpy(expenses[j].category, e->category);
            strcpy(expenses[j].description, e->description);
            expenses[j].amount = e->amount;
            break;
        }
    }
}

void print_expenses() {
    int i, j;
    for (i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i]);
        for (j = 0; j < MAX_EXPENSES; j++) {
            if (strcmp(expenses[j].category, categories[i]) == 0 && expenses[j].description[0]!= '\0') {
                printf("- %s: $%.2f\n", expenses[j].description, expenses[j].amount);
            }
        }
        printf("\n");
    }
}

int main() {
    int choice;
    do {
        printf("1. Add expense\n2. Print expenses\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            Expense e;
            printf("Category: ");
            scanf("%s", e.category);
            printf("Description: ");
            scanf("%s", e.description);
            printf("Amount: $");
            scanf("%lf", &e.amount);
            add_expense(&e);
            break;
        case 2:
            print_expenses();
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);
    return 0;
}