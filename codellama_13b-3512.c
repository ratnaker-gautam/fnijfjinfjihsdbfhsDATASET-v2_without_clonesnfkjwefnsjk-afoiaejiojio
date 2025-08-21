//Code Llama-13B DATASET v1.0 Category: Personal Finance Planner ; Style: careful
// Personal Finance Planner

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct FinancePlan {
  char* name;
  double balance;
  double goal;
  double monthly_contribution;
  double monthly_expenses;
  double interest_rate;
};

void print_finance_plan(struct FinancePlan* plan) {
  printf("Name: %s\n", plan->name);
  printf("Balance: %.2f\n", plan->balance);
  printf("Goal: %.2f\n", plan->goal);
  printf("Monthly Contribution: %.2f\n", plan->monthly_contribution);
  printf("Monthly Expenses: %.2f\n", plan->monthly_expenses);
  printf("Interest Rate: %.2f\n", plan->interest_rate);
}

void calculate_balance(struct FinancePlan* plan) {
  double balance = plan->balance;
  double interest_rate = plan->interest_rate;
  double monthly_contribution = plan->monthly_contribution;
  double monthly_expenses = plan->monthly_expenses;
  double goal = plan->goal;

  while (balance < goal) {
    balance += (monthly_contribution + balance * interest_rate) - monthly_expenses;
  }

  plan->balance = balance;
}

int main() {
  struct FinancePlan plan;
  plan.name = "John Doe";
  plan.balance = 1000.00;
  plan.goal = 10000.00;
  plan.monthly_contribution = 500.00;
  plan.monthly_expenses = 500.00;
  plan.interest_rate = 0.05;

  print_finance_plan(&plan);
  calculate_balance(&plan);
  print_finance_plan(&plan);

  return 0;
}