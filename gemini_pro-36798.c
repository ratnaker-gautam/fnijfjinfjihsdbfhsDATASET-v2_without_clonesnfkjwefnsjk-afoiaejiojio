//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

typedef struct {
    char *description;
    float amount;
    char *category;
    struct tm *date;
} Expense;

int main() {
    Expense expenses[MAX_EXPENSES];
    int num_expenses = 0;

    // Read expenses from a file
    FILE *fp = fopen("expenses.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        // Parse the line into an Expense struct
        Expense expense;
        char *ptr = line;

        expense.description = strtok(ptr, ",");
        expense.amount = atof(strtok(NULL, ","));
        expense.category = strtok(NULL, ",");

        // Parse the date
        char *date_str = strtok(NULL, ",");
        strptime(date_str, "%Y-%m-%d", expense.date);

        // Add the expense to the array
        expenses[num_expenses++] = expense;
    }

    fclose(fp);

    // Print the expenses
    for (int i = 0; i < num_expenses; i++) {
        printf("%s, %.2f, %s, %s\n", expenses[i].description, expenses[i].amount, expenses[i].category, asctime(expenses[i].date));
    }

    return EXIT_SUCCESS;
}