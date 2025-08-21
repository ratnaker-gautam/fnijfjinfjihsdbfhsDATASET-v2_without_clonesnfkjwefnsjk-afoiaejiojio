//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: complete
#include <stdio.h>
#include <stdlib.h>

// Define the main struct for storing financial data
typedef struct {
  double income;
  double expenses[10];
  double savings;
  double debts;
  double net_worth;
} financial_data;

// Function to calculate the net worth
double calculate_net_worth(financial_data *data) {
  double net_worth = data->income - data->expenses[0] - data->expenses[1] - data->expenses[2] - data->expenses[3] - data->expenses[4] - data->expenses[5] - data->expenses[6] - data->expenses[7] - data->expenses[8] - data->expenses[9] - data->debts + data->savings;
  return net_worth;
}

// Function to print the financial data
void print_financial_data(financial_data *data) {
  printf("Income: %.2f\n", data->income);
  printf("Expenses:\n");
  for (int i = 0; i < 10; i++) {
    printf("  - %.2f\n", data->expenses[i]);
  }
  printf("Savings: %.2f\n", data->savings);
  printf("Debts: %.2f\n", data->debts);
  printf("Net worth: %.2f\n", data->net_worth);
}

// Main function
int main() {
  // Create a financial data struct and populate it with sample data
  financial_data data;
  data.income = 5000.0;
  data.expenses[0] = 1000.0; // Rent
  data.expenses[1] = 500.0; // Groceries
  data.expenses[2] = 200.0; // Utilities
  data.expenses[3] = 100.0; // Transportation
  data.expenses[4] = 50.0; // Entertainment
  data.expenses[5] = 50.0; // Clothing
  data.expenses[6] = 25.0; // Healthcare
  data.expenses[7] = 25.0; // Personal care
  data.expenses[8] = 25.0; // Education
  data.expenses[9] = 25.0; // Other
  data.savings = 1000.0;
  data.debts = 500.0;

  // Calculate the net worth
  data.net_worth = calculate_net_worth(&data);

  // Print the financial data
  print_financial_data(&data);

  return 0;
}