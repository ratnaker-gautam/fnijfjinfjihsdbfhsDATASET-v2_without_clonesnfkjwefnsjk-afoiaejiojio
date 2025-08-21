//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: medieval
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
  char *description;
  int amount;
} Expense;

int main() {
  // Declare an array of expenses
  Expense expenses[100];

  // Initialize the array of expenses
  for (int i = 0; i < 100; i++) {
    expenses[i].description = NULL;
    expenses[i].amount = 0;
  }

  // Get the number of expenses from the user
  int num_expenses;
  printf("How many expenses did you have this month?\n");
  scanf("%d", &num_expenses);

  // Get the details of each expense from the user
  for (int i = 0; i < num_expenses; i++) {
    // Get the description of the expense
    char description[100];
    printf("Enter a description for expense %d:\n", i + 1);
    scanf(" %[^\n]", description);

    // Allocate memory for the description
    expenses[i].description = strdup(description);

    // Get the amount of the expense
    int amount;
    printf("Enter the amount of expense %d:\n", i + 1);
    scanf("%d", &amount);

    // Store the amount
    expenses[i].amount = amount;
  }

  // Calculate the total amount of expenses
  int total_amount = 0;
  for (int i = 0; i < num_expenses; i++) {
    total_amount += expenses[i].amount;
  }

  // Print the total amount of expenses
  printf("Your total expenses for this month are %d silver pieces.\n", total_amount);

  // Free the memory allocated for the descriptions
  for (int i = 0; i < num_expenses; i++) {
    free(expenses[i].description);
  }

  return 0;
}