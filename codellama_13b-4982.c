//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: complex
/*
 * mortgage_calculator.c
 *
 * A C program that calculates the monthly mortgage payment
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the monthly mortgage payment
float calculate_mortgage_payment(float principal, float interest_rate, int term) {
  // Calculate the interest rate per period
  float interest_rate_per_period = interest_rate / 100.0 / 12.0;

  // Calculate the number of periods
  int number_of_periods = term * 12;

  // Calculate the monthly payment
  float monthly_payment = (principal * interest_rate_per_period) / (1.0 - pow(1.0 + interest_rate_per_period, -number_of_periods));

  return monthly_payment;
}

// Function to calculate the total interest paid
float calculate_total_interest_paid(float principal, float interest_rate, int term) {
  // Calculate the monthly payment
  float monthly_payment = calculate_mortgage_payment(principal, interest_rate, term);

  // Calculate the number of periods
  int number_of_periods = term * 12;

  // Calculate the total interest paid
  float total_interest_paid = number_of_periods * monthly_payment - principal;

  return total_interest_paid;
}

int main() {
  // Get the principal amount
  printf("Enter the principal amount: ");
  float principal;
  scanf("%f", &principal);

  // Get the interest rate
  printf("Enter the interest rate: ");
  float interest_rate;
  scanf("%f", &interest_rate);

  // Get the term in years
  printf("Enter the term in years: ");
  int term;
  scanf("%d", &term);

  // Calculate the monthly payment
  float monthly_payment = calculate_mortgage_payment(principal, interest_rate, term);

  // Calculate the total interest paid
  float total_interest_paid = calculate_total_interest_paid(principal, interest_rate, term);

  // Print the results
  printf("The monthly payment is: %f\n", monthly_payment);
  printf("The total interest paid is: %f\n", total_interest_paid);

  return 0;
}