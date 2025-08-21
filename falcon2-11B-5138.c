//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_AMOUNT 1000

typedef struct {
    char name[50];
    int amount;
} expense_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Failed to open file '%s'\n", argv[1]);
        return 1;
    }

    expense_t expenses[MAX_EXPENSES];
    int num_expenses = 0;

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (line[0] == '#') {
            continue;
        }

        char *name_end = strchr(line, ':');
        if (name_end == NULL) {
            printf("Invalid expense format in line '%s'\n", line);
            continue;
        }

        char *amount_end = strchr(name_end + 1, ':');
        if (amount_end == NULL) {
            printf("Invalid expense format in line '%s'\n", line);
            continue;
        }

        strncpy(expenses[num_expenses].name, line, name_end - line);
        expenses[num_expenses].name[name_end - line] = '\0';

        char *amount_ptr = amount_end + 1;
        int amount = strtol(amount_ptr, NULL, 10);
        if (amount > MAX_AMOUNT) {
            printf("Invalid expense amount '%s' in line '%s'\n", amount_ptr, line);
            continue;
        }

        expenses[num_expenses].amount = amount;
        num_expenses++;
    }

    fclose(fp);

    if (num_expenses == 0) {
        printf("No expenses found in '%s'\n", argv[1]);
        return 0;
    }

    printf("Total expenses: %d\n", num_expenses);

    for (int i = 0; i < num_expenses; i++) {
        printf("Name: %s, Amount: %d\n", expenses[i].name, expenses[i].amount);
    }

    return 0;
}