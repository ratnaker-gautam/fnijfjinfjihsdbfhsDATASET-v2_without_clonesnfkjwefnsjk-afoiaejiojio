//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: energetic
// Expense Tracker in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define struct for storing expense data
typedef struct {
  char name[20];
  float amount;
} Expense;

// Define array of Expense structs
Expense expenses[100];

// Function to add an expense
void addExpense(char name[], float amount) {
  int i;
  for (i = 0; i < 100; i++) {
    if (strcmp(expenses[i].name, "") == 0) {
      strcpy(expenses[i].name, name);
      expenses[i].amount = amount;
      break;
    }
  }
}

// Function to print all expenses
void printExpenses() {
  int i;
  printf("Expenses:\n");
  for (i = 0; i < 100; i++) {
    if (strcmp(expenses[i].name, "") != 0) {
      printf("  %s: %f\n", expenses[i].name, expenses[i].amount);
    }
  }
}

// Function to calculate total expenses
float totalExpenses() {
  int i;
  float total = 0;
  for (i = 0; i < 100; i++) {
    if (strcmp(expenses[i].name, "") != 0) {
      total += expenses[i].amount;
    }
  }
  return total;
}

// Main function
int main() {
  addExpense("Groceries", 100.00);
  addExpense("Rent", 1500.00);
  addExpense("Entertainment", 50.00);
  printExpenses();
  printf("Total expenses: %f\n", totalExpenses());
  return 0;
}