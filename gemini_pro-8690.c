//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define the types of expenses
typedef enum {
   Romeo,
  Juliet,
  Tybalt,
  Mercutio,
  Benvolio,
  Paris
} ExpenseType;

// Define the struct for an expense
typedef struct Expense {
  ExpenseType type;
  float amount;
  char *description;
} Expense;

// Create an array of expenses
Expense expenses[] = {
  { Romeo, 100.00, "A pair of new shoes" },
  { Juliet, 50.00, "A new dress" },
  { Tybalt, 25.00, "A sword" },
  { Mercutio, 15.00, "A dagger" },
  { Benvolio, 10.00, "A potion" },
  { Paris, 5.00, "A ring" }
};

// Get the total amount of expenses
float get_total_amount(Expense *expenses, int num_expenses) {
  float total = 0.0;
  for (int i = 0; i < num_expenses; i++) {
    total += expenses[i].amount;
  }
  return total;
}

// Print the expenses
void print_expenses(Expense *expenses, int num_expenses) {
  for (int i = 0; i < num_expenses; i++) {
    printf("%s: $%.2f\n", expenses[i].description, expenses[i].amount);
  }
}

// Main function
int main() {
  // Get the total amount of expenses
  float total = get_total_amount(expenses, 6);

  // Print the expenses
  print_expenses(expenses, 6);

  // Print the total amount of expenses
  printf("\nTotal: $%.2f\n", total);

  return 0;
}