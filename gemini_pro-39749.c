//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the function to calculate the monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int num_months) {
  // Convert the annual interest rate to a monthly interest rate
  double monthly_interest_rate = interest_rate / 12;

  // Calculate the monthly payment
  double monthly_payment = principal * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -num_months));

  return monthly_payment;
}

// Define the function to get the user input
void get_user_input(double *principal, double *interest_rate, int *num_months) {
  // Get the principal amount from the user
  printf("Enter the principal amount: ");
  scanf("%lf", principal);

  // Get the annual interest rate from the user
  printf("Enter the annual interest rate (as a percentage): ");
  scanf("%lf", interest_rate);

  // Convert the annual interest rate to a monthly interest rate
  *interest_rate /= 12;

  // Get the number of months from the user
  printf("Enter the number of months: ");
  scanf("%d", num_months);
}

// Define the function to print the results
void print_results(double monthly_payment, double total_interest, double total_cost) {
  // Print the monthly payment
  printf("Your monthly payment is: $%.2f\n", monthly_payment);

  // Print the total interest paid
  printf("The total interest paid is: $%.2f\n", total_interest);

  // Print the total cost of the loan
  printf("The total cost of the loan is: $%.2f\n", total_cost);
}

// Define the main function
int main() {
  // Declare the variables to store the user input
  double principal;
  double interest_rate;
  int num_months;

  // Get the user input
  get_user_input(&principal, &interest_rate, &num_months);

  // Calculate the monthly payment
  double monthly_payment = calculate_monthly_payment(principal, interest_rate, num_months);

  // Calculate the total interest paid
  double total_interest = monthly_payment * num_months - principal;

  // Calculate the total cost of the loan
  double total_cost = monthly_payment * num_months;

  // Print the results
  print_results(monthly_payment, total_interest, total_cost);

  return 0;
}