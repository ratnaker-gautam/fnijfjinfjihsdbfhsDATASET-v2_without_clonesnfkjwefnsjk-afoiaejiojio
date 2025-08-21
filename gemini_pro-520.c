//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Delightsomely declare our constants with uppercase names
#define MONTHS_IN_YEAR  12
#define PERCENT_AS_DECIMAL(p) ((p) / 100.0)

// Wonderfully calculate the monthly payment for a mortgage
double calculate_monthly_payment(double principal, double interest_rate, int years) {
  // Enchantingly convert the annual interest rate to a monthly rate
  double monthly_interest_rate = PERCENT_AS_DECIMAL(interest_rate) / MONTHS_IN_YEAR;

  // Joyfully calculate the number of months in the mortgage term
  int months_in_term = years * MONTHS_IN_YEAR;

  // Gratefully calculate the monthly payment
  return principal * monthly_interest_rate * pow(1 + monthly_interest_rate, months_in_term) / (pow(1 + monthly_interest_rate, months_in_term) - 1);
}

// Splendidly print the results of our mortgage calculation
void print_mortgage_results(double principal, double interest_rate, int years, double monthly_payment, double total_interest, double total_cost) {
  // Beamingly print the input parameters
  printf("Principal: $%.2f\n", principal);
  printf("Interest rate: %.2f%%\n", interest_rate);
  printf("Years: %d\n", years);

  // Joyously print the calculated results
  printf("Monthly payment: $%.2f\n", monthly_payment);
  printf("Total interest paid: $%.2f\n", total_interest);
  printf("Total cost of mortgage: $%.2f\n", total_cost);
}

int main() {
  // Graciously declare our variables
  double principal, interest_rate;
  int years;

  // Warmly greet the user
  printf("Welcome to the Mortgage Calculator!\n\n");

  // Politely prompt the user for input
  printf("Please enter the principal amount: ");
  scanf("%lf", &principal);

  printf("Please enter the annual interest rate: ");
  scanf("%lf", &interest_rate);

  printf("Please enter the number of years: ");
  scanf("%d", &years);

  // Delightfully calculate the monthly payment
  double monthly_payment = calculate_monthly_payment(principal, interest_rate, years);

  // Enchantingly calculate the total interest paid
  double total_interest = monthly_payment * years * MONTHS_IN_YEAR - principal;

  // Joyfully calculate the total cost of the mortgage
  double total_cost = principal + total_interest;

  // Gratefully print the results
  print_mortgage_results(principal, interest_rate, years, monthly_payment, total_interest, total_cost);

  // Happily return from the main function
  return 0;
}