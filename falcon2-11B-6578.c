//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EXPENSE 100

typedef struct {
    char name[20];
    int amount;
    char category[20];
    int date;
} Expense;

int main() {
    srand(time(NULL));

    Expense expenses[MAX_EXPENSE] = {0};

    // Initialize first expense
    for(int i = 0; i < MAX_EXPENSE; i++) {
        Expense expense;
        expense.name[0] = 'E';
        expense.name[1] = '1';
        expense.name[2] = '2';
        expense.name[3] = '3';
        expense.name[4] = '4';
        expense.name[5] = '5';
        expense.name[6] = '6';
        expense.name[7] = '7';
        expense.name[8] = '8';
        expense.name[9] = '9';
        expense.name[10] = '0';
        expense.amount = rand() % 100;
        expense.category[0] = 'B';
        expense.category[1] = 'u';
        expense.category[2] = 'r';
        expense.category[3] = 'g';
        expense.category[4] = 'e';
        expense.category[5] = 'r';
        expense.date = rand() % 1000 + 2000;
        expenses[i] = expense;
    }

    printf("Expense Tracker\n");
    printf("================\n");
    printf("Date          |  Expense Name  |  Amount    |  Category\n");
    printf("----------------\n");

    // Print expenses
    for(int i = 0; i < MAX_EXPENSE; i++) {
        Expense expense = expenses[i];
        printf("%04d | %s | %d | %s\n", expense.date, expense.name, expense.amount, expense.category);
    }

    return 0;
}