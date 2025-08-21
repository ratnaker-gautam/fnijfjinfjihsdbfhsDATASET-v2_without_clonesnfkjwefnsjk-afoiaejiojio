//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the monthly payment of a mortgage
double calculate_mortgage_payment(double principal, double interest_rate, int loan_term) {
  // Convert the interest rate from a percentage to a decimal
  double monthly_interest_rate = interest_rate / 100 / 12;

  // Calculate the number of months in the loan term
  int number_of_months = loan_term * 12;

  // Calculate the monthly payment
  double monthly_payment = principal * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -number_of_months));

  return monthly_payment;
}

// Function to print the results of the mortgage calculation
void print_mortgage_results(double principal, double interest_rate, int loan_term, double monthly_payment, double total_interest_paid, double total_cost_of_loan) {
  printf("Principal: $%.2f\n", principal);
  printf("Interest rate: %.2f%%\n", interest_rate);
  printf("Loan term: %d years\n", loan_term);
  printf("Monthly payment: $%.2f\n", monthly_payment);
  printf("Total interest paid: $%.2f\n", total_interest_paid);
  printf("Total cost of loan: $%.2f\n", total_cost_of_loan);
}

int main() {
  // Get the loan information from the user
  double principal;
  printf("Enter the loan amount: ");
  scanf("%lf", &principal);

  double interest_rate;
  printf("Enter the interest rate: ");
  scanf("%lf", &interest_rate);

  int loan_term;
  printf("Enter the loan term (in years): ");
  scanf("%d", &loan_term);

  // Calculate the monthly payment, total interest paid, and total cost of the loan
  double monthly_payment = calculate_mortgage_payment(principal, interest_rate, loan_term);
  double total_interest_paid = monthly_payment * loan_term * 12 - principal;
  double total_cost_of_loan = principal + total_interest_paid;

  // Print the results of the mortgage calculation
  print_mortgage_results(principal, interest_rate, loan_term, monthly_payment, total_interest_paid, total_cost_of_loan);

  return 0;
}