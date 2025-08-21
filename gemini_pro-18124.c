//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants
#define MONTHS_IN_YEAR 12

// Define the loan parameters
double principal;
double interest_rate;
double loan_term;

// Define the monthly payment
double monthly_payment;

// Calculate the monthly payment
double calculate_monthly_payment(double principal, double interest_rate, double loan_term) {
  // Convert the interest rate to a monthly rate
  double monthly_interest_rate = interest_rate / MONTHS_IN_YEAR;

  // Calculate the monthly payment
  monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -loan_term * MONTHS_IN_YEAR));

  return monthly_payment;
}

// Get the loan parameters from the user
void get_loan_parameters() {
  printf("Enter the principal amount: ");
  scanf("%lf", &principal);

  printf("Enter the annual interest rate: ");
  scanf("%lf", &interest_rate);

  printf("Enter the loan term in years: ");
  scanf("%lf", &loan_term);
}

// Print the monthly payment
void print_monthly_payment() {
  printf("The monthly payment is: $%.2f\n", monthly_payment);
}

// Main function
int main() {
  // Get the loan parameters from the user
  get_loan_parameters();

  // Calculate the monthly payment
  monthly_payment = calculate_monthly_payment(principal, interest_rate, loan_term);

  // Print the monthly payment
  print_monthly_payment();

  return 0;
}