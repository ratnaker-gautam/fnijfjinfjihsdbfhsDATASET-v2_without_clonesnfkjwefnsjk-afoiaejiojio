//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of years for the mortgage
#define MAX_YEARS 30

// Define the maximum loan amount
#define MAX_LOAN 1000000

// Define the minimum down payment percentage
#define MIN_DOWN_PAYMENT 5

// Define the maximum interest rate
#define MAX_INTEREST_RATE 10

// Define the minimum monthly payment
#define MIN_MONTHLY_PAYMENT 100

// Define the error message for invalid input
#define INVALID_INPUT "Invalid input. Please try again."

// Get the user input
void get_user_input(double *principal, double *interest_rate, int *years, double *down_payment) {
  // Get the principal amount
  printf("Enter the principal amount: ");
  scanf("%lf", principal);

  // Get the interest rate
  printf("Enter the interest rate (%%): ");
  scanf("%lf", interest_rate);

  // Get the number of years
  printf("Enter the number of years: ");
  scanf("%d", years);

  // Get the down payment
  printf("Enter the down payment (%%): ");
  scanf("%lf", down_payment);
}

// Validate the user input
int validate_user_input(double principal, double interest_rate, int years, double down_payment) {
  // Check if the principal amount is valid
  if (principal <= 0 || principal > MAX_LOAN) {
    printf(INVALID_INPUT);
    return 0;
  }

  // Check if the interest rate is valid
  if (interest_rate <= 0 || interest_rate > MAX_INTEREST_RATE) {
    printf(INVALID_INPUT);
    return 0;
  }

  // Check if the number of years is valid
  if (years <= 0 || years > MAX_YEARS) {
    printf(INVALID_INPUT);
    return 0;
  }

  // Check if the down payment is valid
  if (down_payment < MIN_DOWN_PAYMENT || down_payment > 100) {
    printf(INVALID_INPUT);
    return 0;
  }

  // Return 1 if the input is valid
  return 1;
}

// Calculate the monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int years, double down_payment) {
  // Calculate the loan amount
  double loan_amount = principal - (principal * down_payment / 100);

  // Calculate the monthly interest rate
  double monthly_interest_rate = interest_rate / 100 / 12;

  // Calculate the number of months
  int months = years * 12;

  // Calculate the monthly payment
  double monthly_payment = loan_amount * monthly_interest_rate * pow(1 + monthly_interest_rate, months) / (pow(1 + monthly_interest_rate, months) - 1);

  // Return the monthly payment
  return monthly_payment;
}

// Print the results
void print_results(double principal, double interest_rate, int years, double down_payment, double monthly_payment) {
  // Print the principal amount
  printf("Principal amount: $%.2f\n", principal);

  // Print the interest rate
  printf("Interest rate: %.2f%%\n", interest_rate);

  // Print the number of years
  printf("Number of years: %d\n", years);

  // Print the down payment
  printf("Down payment: %.2f%%\n", down_payment);

  // Print the monthly payment
  printf("Monthly payment: $%.2f\n", monthly_payment);
}

// Main function
int main() {
  // Declare the variables
  double principal, interest_rate, down_payment;
  int years;

  // Get the user input
  get_user_input(&principal, &interest_rate, &years, &down_payment);

  // Validate the user input
  if (!validate_user_input(principal, interest_rate, years, down_payment)) {
    return 1;
  }

  // Calculate the monthly payment
  double monthly_payment = calculate_monthly_payment(principal, interest_rate, years, down_payment);

  // Print the results
  print_results(principal, interest_rate, years, down_payment, monthly_payment);

  // Return 0
  return 0;
}