//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

struct expense {
    char category[50];
    char description[100];
    float amount;
    time_t date;
};

int main() {
    FILE *fp;
    struct expense expenses[MAX_EXPENSES];
    int num_expenses = 0;
    char input_buffer[200];
    char category[50];
    char description[100];
    float amount;
    time_t date;

    // Open the expenses file for reading
    fp = fopen("expenses.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open expenses file.\n");
        return 1;
    }

    // Read in each expense from the file
    while (fscanf(fp, "%s %s %f %ld\n", category, description, &amount, &date) == 4) {
        // Add the expense to the array
        strcpy(expenses[num_expenses].category, category);
        strcpy(expenses[num_expenses].description, description);
        expenses[num_expenses].amount = amount;
        expenses[num_expenses].date = date;
        num_expenses++;
    }

    // Close the expenses file
    fclose(fp);

    // Print out the expenses
    for (int i = 0; i < num_expenses; i++) {
        printf("%s %s $%.2f %s\n", expenses[i].category, expenses[i].description, expenses[i].amount, ctime(&expenses[i].date));
    }

    return 0;
}