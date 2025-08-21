//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the monthly payment for a mortgage
double calculate_monthly_payment(double principal, double interest_rate, int term) {
  // Convert the interest rate and term to monthly values
  double monthly_interest_rate = interest_rate / 100 / 12;
  int months = term * 12;

  // Calculate the monthly payment
  double monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -months));

  return monthly_payment;
}

// Function to calculate the total interest paid over the term of the mortgage
double calculate_total_interest_paid(double principal, double interest_rate, int term) {
  // Convert the interest rate and term to monthly values
  double monthly_interest_rate = interest_rate / 100 / 12;
  int months = term * 12;

  // Calculate the monthly payment
  double monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -months));

  // Calculate the total interest paid
  double total_interest_paid = monthly_payment * months - principal;

  return total_interest_paid;
}

// Function to print the results of the mortgage calculation
void print_results(double principal, double interest_rate, int term, double monthly_payment, double total_interest_paid) {
  // Print the input parameters
  printf("Principal: $%.2f\n", principal);
  printf("Interest rate: %.2f%%\n", interest_rate);
  printf("Term: %d years\n", term);

  // Print the results
  printf("Monthly payment: $%.2f\n", monthly_payment);
  printf("Total interest paid: $%.2f\n", total_interest_paid);
}

// Function to get the user input
void get_user_input(double *principal, double *interest_rate, int *term) {
  // Prompt the user for the input parameters
  printf("Enter the principal amount: ");
  scanf("%lf", principal);

  printf("Enter the interest rate: ");
  scanf("%lf", interest_rate);

  printf("Enter the term in years: ");
  scanf("%d", term);
}

// Main function
int main() {
  // Get the user input
  double principal, interest_rate;
  int term;
  get_user_input(&principal, &interest_rate, &term);

  // Calculate the monthly payment and total interest paid
  double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
  double total_interest_paid = calculate_total_interest_paid(principal, interest_rate, term);

  // Print the results
  print_results(principal, interest_rate, term, monthly_payment, total_interest_paid);

  return 0;
}