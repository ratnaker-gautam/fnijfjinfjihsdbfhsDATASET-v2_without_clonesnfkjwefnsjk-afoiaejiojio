//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

typedef struct expense {
    char date[20];
    double amount;
    char category[20];
} Expense;

typedef struct expense_list {
    Expense expenses[100];
    int size;
    int max_size;
} ExpenseList;

ExpenseList create_expense_list() {
    ExpenseList list;
    list.size = 0;
    list.max_size = 100;
    return list;
}

void add_expense(ExpenseList* list, char* date, double amount, char* category) {
    if (list->size < list->max_size) {
        Expense expense = {date, amount, category};
        list->expenses[list->size] = expense;
        list->size++;
    } else {
        printf("Expense list is full.\n");
    }
}

void remove_expense(ExpenseList* list, int index) {
    if (index >= 0 && index < list->size) {
        memmove(&(list->expenses[index]), &(list->expenses[index+1]), (list->size-index)*sizeof(Expense));
        list->size--;
    } else {
        printf("Invalid index.\n");
    }
}

void update_expense(ExpenseList* list, int index, char* date, double amount, char* category) {
    if (index >= 0 && index < list->size) {
        Expense expense = list->expenses[index];
        strcpy(expense.date, date);
        expense.amount = amount;
        strcpy(expense.category, category);
    } else {
        printf("Invalid index.\n");
    }
}

void print_expenses(ExpenseList* list) {
    if (list->size > 0) {
        printf("Expenses:\n");
        for (int i = 0; i < list->size; i++) {
            printf("Date: %s, Amount: %f, Category: %s\n", list->expenses[i].date, list->expenses[i].amount, list->expenses[i].category);
        }
    } else {
        printf("No expenses found.\n");
    }
}

int main() {
    ExpenseList list = create_expense_list();

    add_expense(&list, "2022-01-01", 100.0, "food");
    add_expense(&list, "2022-01-02", 50.0, "clothing");
    add_expense(&list, "2022-01-03", 200.0, "entertainment");

    print_expenses(&list);

    remove_expense(&list, 1);
    print_expenses(&list);

    update_expense(&list, 0, "2022-01-04", 150.0, "travel");
    print_expenses(&list);

    return 0;
}