//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: enthusiastic
/*
 * Mortgage Calculator
 * By: [Your Name]
 *
 * Calculates the monthly mortgage payment based on the loan amount, interest rate, and loan term.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define constants
#define MONTHS_IN_YEAR 12
#define PI 3.14159265359

// Function to calculate the monthly mortgage payment
float calculate_monthly_payment(float loan_amount, float interest_rate, int loan_term) {
  // Calculate the monthly interest rate
  float monthly_interest_rate = interest_rate / MONTHS_IN_YEAR;

  // Calculate the number of payments
  int number_of_payments = loan_term * MONTHS_IN_YEAR;

  // Calculate the present value of the loan
  float present_value = loan_amount / (1 - pow((1 + monthly_interest_rate), -number_of_payments));

  // Calculate the monthly payment
  float monthly_payment = present_value * monthly_interest_rate / (1 - pow((1 + monthly_interest_rate), -number_of_payments));

  return monthly_payment;
}

// Function to calculate the total interest paid over the life of the loan
float calculate_total_interest(float loan_amount, float interest_rate, int loan_term) {
  // Calculate the monthly interest rate
  float monthly_interest_rate = interest_rate / MONTHS_IN_YEAR;

  // Calculate the number of payments
  int number_of_payments = loan_term * MONTHS_IN_YEAR;

  // Calculate the total interest paid
  float total_interest = loan_amount * monthly_interest_rate * number_of_payments;

  return total_interest;
}

// Main function
int main() {
  // Get user input for loan amount, interest rate, and loan term
  float loan_amount, interest_rate;
  int loan_term;
  printf("Enter loan amount: ");
  scanf("%f", &loan_amount);
  printf("Enter interest rate (as a decimal): ");
  scanf("%f", &interest_rate);
  printf("Enter loan term (in years): ");
  scanf("%d", &loan_term);

  // Calculate the monthly payment and total interest
  float monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, loan_term);
  float total_interest = calculate_total_interest(loan_amount, interest_rate, loan_term);

  // Print the results
  printf("Monthly payment: $%.2f\n", monthly_payment);
  printf("Total interest paid: $%.2f\n", total_interest);

  return 0;
}