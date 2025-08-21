//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Function to calculate the monthly payment on a mortgage
double calculate_monthly_payment(double loan_amount, double interest_rate, int loan_term) {
  // Convert the interest rate from a percentage to a decimal
  double monthly_interest_rate = interest_rate / 100.0 / 12.0;

  // Calculate the number of months in the loan term
  int number_of_months = loan_term * 12;

  // Calculate the monthly payment
  double monthly_payment = loan_amount * monthly_interest_rate * pow(1 + monthly_interest_rate, number_of_months) / (pow(1 + monthly_interest_rate, number_of_months) - 1);

  return monthly_payment;
}

// Function to calculate the total amount of interest paid on a mortgage
double calculate_total_interest_paid(double loan_amount, double interest_rate, int loan_term) {
  // Calculate the monthly payment
  double monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, loan_term);

  // Calculate the total number of payments
  int number_of_payments = loan_term * 12;

  // Calculate the total amount of interest paid
  double total_interest_paid = number_of_payments * monthly_payment - loan_amount;

  return total_interest_paid;
}

// Function to print the results of the mortgage calculation
void print_results(double loan_amount, double interest_rate, int loan_term, double monthly_payment, double total_interest_paid) {
  // Print the loan amount, interest rate, and loan term
  printf("Loan amount: $%.2f\n", loan_amount);
  printf("Interest rate: %.2f%%\n", interest_rate);
  printf("Loan term: %d years\n", loan_term);

  // Print the monthly payment and total interest paid
  printf("Monthly payment: $%.2f\n", monthly_payment);
  printf("Total interest paid: $%.2f\n", total_interest_paid);
}

// Main function
int main() {
  // Define the loan amount, interest rate, and loan term
  double loan_amount = 200000.0;
  double interest_rate = 3.5;
  int loan_term = 30;

  // Calculate the monthly payment and total interest paid
  double monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, loan_term);
  double total_interest_paid = calculate_total_interest_paid(loan_amount, interest_rate, loan_term);

  // Print the results of the mortgage calculation
  print_results(loan_amount, interest_rate, loan_term, monthly_payment, total_interest_paid);

  return 0;
}