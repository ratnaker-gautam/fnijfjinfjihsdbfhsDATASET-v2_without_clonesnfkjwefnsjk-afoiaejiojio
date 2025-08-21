//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: modular
#include <stdio.h>
#include <math.h>

// Function to calculate the monthly payment
double calculate_monthly_payment(double principal, double interest, int years) {
  // Convert the interest rate to a monthly rate
  double monthly_interest = interest / 12;

  // Calculate the number of months
  int months = years * 12;

  // Calculate the monthly payment
  double monthly_payment = (principal * monthly_interest) / (1 - pow((1 + monthly_interest), -months));

  return monthly_payment;
}

// Function to get the user input
void get_user_input(double *principal, double *interest, int *years) {
  // Get the principal amount
  printf("Enter the principal amount: ");
  scanf("%lf", principal);

  // Get the interest rate
  printf("Enter the interest rate (as a percentage): ");
  scanf("%lf", interest);

  // Get the number of years
  printf("Enter the number of years: ");
  scanf("%d", years);
}

// Function to print the results
void print_results(double monthly_payment, double total_interest, double total_cost) {
  // Print the monthly payment
  printf("Monthly payment: $%.2f\n", monthly_payment);

  // Print the total interest paid
  printf("Total interest paid: $%.2f\n", total_interest);

  // Print the total cost of the loan
  printf("Total cost of the loan: $%.2f\n", total_cost);
}

// Main function
int main() {
  // Get the user input
  double principal, interest;
  int years;
  get_user_input(&principal, &interest, &years);

  // Calculate the monthly payment
  double monthly_payment = calculate_monthly_payment(principal, interest, years);

  // Calculate the total interest paid
  double total_interest = (monthly_payment * 12 * years) - principal;

  // Calculate the total cost of the loan
  double total_cost = principal + total_interest;

  // Print the results
  print_results(monthly_payment, total_interest, total_cost);

  return 0;
}