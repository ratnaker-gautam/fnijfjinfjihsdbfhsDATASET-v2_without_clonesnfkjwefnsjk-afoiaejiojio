//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: retro
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Calculate the monthly payment for a mortgage loan.
double calc_monthly_payment(double loan_amount, double interest_rate, int loan_term) {
  // Convert the interest rate to a monthly rate.
  double monthly_interest_rate = interest_rate / 12.0;

  // Calculate the number of months in the loan term.
  int num_months = loan_term * 12;

  // Calculate the monthly payment.
  double monthly_payment = loan_amount * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -num_months));

  // Return the monthly payment.
  return monthly_payment;
}

// Print the results of the mortgage calculation.
void print_results(double loan_amount, double interest_rate, int loan_term, double monthly_payment) {
  // Print the loan amount.
  printf("Loan amount: $%.2f\n", loan_amount);

  // Print the interest rate.
  printf("Interest rate: %.2f%%\n", interest_rate);

  // Print the loan term.
  printf("Loan term: %d years\n", loan_term);

  // Print the monthly payment.
  printf("Monthly payment: $%.2f\n", monthly_payment);
}

// Get the input data from the user.
void get_input_data(double *loan_amount, double *interest_rate, int *loan_term) {
  // Prompt the user for the loan amount.
  printf("Enter the loan amount: ");
  scanf("%lf", loan_amount);

  // Prompt the user for the interest rate.
  printf("Enter the interest rate (%%): ");
  scanf("%lf", interest_rate);

  // Prompt the user for the loan term.
  printf("Enter the loan term (years): ");
  scanf("%d", loan_term);
}

// Main function.
int main() {
  // Get the input data from the user.
  double loan_amount;
  double interest_rate;
  int loan_term;
  get_input_data(&loan_amount, &interest_rate, &loan_term);

  // Calculate the monthly payment.
  double monthly_payment = calc_monthly_payment(loan_amount, interest_rate, loan_term);

  // Print the results of the mortgage calculation.
  print_results(loan_amount, interest_rate, loan_term, monthly_payment);

  return 0;
}