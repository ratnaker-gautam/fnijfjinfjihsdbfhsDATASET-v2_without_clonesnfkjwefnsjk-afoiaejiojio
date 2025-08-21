//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define MONTHS_IN_YEAR 12

// Function prototypes
double calculate_payment(double principal, double interest_rate, int years);
void print_payment(double payment);

int main() {
  // Welcome message
  printf("Welcome to the Mortgage Calculator!\n");

  // Get user input
  double principal;
  printf("Enter the loan amount: ");
  scanf("%lf", &principal);

  double interest_rate;
  printf("Enter the annual interest rate (as a decimal): ");
  scanf("%lf", &interest_rate);

  int years;
  printf("Enter the loan term in years: ");
  scanf("%d", &years);

  // Calculate the monthly payment
  double payment = calculate_payment(principal, interest_rate, years);

  // Print the payment
  print_payment(payment);

  return 0;
}

// Function to calculate the monthly payment
double calculate_payment(double principal, double interest_rate, int years) {
  // Convert the annual interest rate to a monthly interest rate
  double monthly_interest_rate = interest_rate / MONTHS_IN_YEAR;

  // Calculate the number of months in the loan term
  int months = years * MONTHS_IN_YEAR;

  // Calculate the monthly payment
  double payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -months));

  return payment;
}

// Function to print the monthly payment
void print_payment(double payment) {
  printf("Your monthly payment is: $%.2f\n", payment);
}