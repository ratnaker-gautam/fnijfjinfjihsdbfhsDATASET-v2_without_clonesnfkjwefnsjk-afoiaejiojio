//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 100
#define MAX_AMOUNT_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char amount[MAX_AMOUNT_LEN];
    float value;
} expense;

void add_expense(expense *list, int count, char *name, char *amount) {
    if (count >= MAX_ITEMS) {
        printf("Error: Expense list is full.\n");
        return;
    }
    strcpy(list[count].name, name);
    strcpy(list[count].amount, amount);
    list[count].value = atof(amount);
    count++;
}

void display_expenses(expense *list, int count) {
    printf("Expense List:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: $%.2f\n", list[i].name, list[i].value);
    }
}

void calculate_total(expense *list, int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += list[i].value;
    }
    printf("Total Expenses: $%.2f\n", total);
}

int main() {
    expense list[MAX_ITEMS];
    int count = 0;

    add_expense(list, count, "Groceries", "100.00");
    add_expense(list, count, "Rent", "800.00");
    add_expense(list, count, "Utilities", "150.00");
    add_expense(list, count, "Entertainment", "50.00");

    display_expenses(list, count);
    calculate_total(list, count);

    return 0;
}