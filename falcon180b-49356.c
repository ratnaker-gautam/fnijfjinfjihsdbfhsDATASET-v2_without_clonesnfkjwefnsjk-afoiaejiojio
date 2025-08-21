//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char amount[MAX_AMOUNT_LENGTH];
    int is_income;
} item_t;

void add_item(item_t items[], int count, char* name, char* amount, int is_income) {
    if (count >= MAX_ITEMS) {
        printf("ERROR: Maximum number of items reached.\n");
        return;
    }

    strncpy(items[count].name, name, MAX_NAME_LENGTH);
    strncpy(items[count].amount, amount, MAX_AMOUNT_LENGTH);
    items[count].is_income = is_income;

    count++;
}

void display_items(item_t items[], int count) {
    printf("Items:\n");

    for (int i = 0; i < count; i++) {
        printf("%s %s %s\n", items[i].name, items[i].amount, items[i].is_income? "Income" : "Expense");
    }
}

void calculate_total(item_t items[], int count) {
    int total_income = 0;
    int total_expense = 0;

    for (int i = 0; i < count; i++) {
        if (items[i].is_income) {
            total_income += atoi(items[i].amount);
        } else {
            total_expense += atoi(items[i].amount);
        }
    }

    printf("Total Income: %d\n", total_income);
    printf("Total Expense: %d\n", total_expense);
    printf("Net Balance: %d\n", total_income - total_expense);
}

int main() {
    item_t items[MAX_ITEMS];
    int count = 0;

    add_item(items, count, "Salary", "5000", 1);
    add_item(items, count, "Rent", "2000", 0);
    add_item(items, count, "Groceries", "1000", 0);
    add_item(items, count, "Utility Bills", "500", 0);

    display_items(items, count);
    calculate_total(items, count);

    return 0;
}