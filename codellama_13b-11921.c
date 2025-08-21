//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: futuristic
// Expense Tracker Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent an expense
typedef struct {
  char* category;
  char* description;
  float amount;
} Expense;

// Function to add an expense
void addExpense(Expense* expenses[], int* size) {
  // Get user input
  char category[100], description[100];
  float amount;
  printf("Enter category: ");
  scanf("%s", category);
  printf("Enter description: ");
  scanf("%s", description);
  printf("Enter amount: ");
  scanf("%f", &amount);

  // Create new expense
  Expense* new_expense = malloc(sizeof(Expense));
  new_expense->category = strdup(category);
  new_expense->description = strdup(description);
  new_expense->amount = amount;

  // Add new expense to array
  expenses = realloc(expenses, (*size + 1) * sizeof(Expense));
  expenses[*size] = new_expense;
  *size += 1;
}

// Function to calculate total expenses
float totalExpenses(Expense* expenses[], int size) {
  float total = 0.0;
  for (int i = 0; i < size; i++) {
    total += expenses[i]->amount;
  }
  return total;
}

// Function to print expenses
void printExpenses(Expense* expenses[], int size) {
  for (int i = 0; i < size; i++) {
    printf("%s - %s: $%.2f\n", expenses[i]->category, expenses[i]->description, expenses[i]->amount);
  }
}

int main() {
  // Create an array of expenses
  Expense* expenses[100];
  int size = 0;

  // Add some expenses
  addExpense(expenses, &size);
  addExpense(expenses, &size);
  addExpense(expenses, &size);

  // Print total expenses
  float total = totalExpenses(expenses, size);
  printf("Total expenses: $%.2f\n", total);

  // Print all expenses
  printExpenses(expenses, size);

  return 0;
}