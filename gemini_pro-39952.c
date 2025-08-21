//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <assert.h>

// Paranoid Mortgage Calculator

// Constants
const double MORTGAGE_TERM_MONTHS = 12 * 30;
const double MORTGAGE_RATE_ANNUAL_PERCENT = 5.5;
const double MORTGAGE_LOAN_AMOUNT = 200000;
const double MORTGAGE_DOWN_PAYMENT = 20000;
const double MORTGAGE_LOAN_PERIOD_MONTHS = 360;
const double MORTGAGE_INSURANCE_RATE_ANNUAL_PERCENT = 0.5;
const double MORTGAGE_PROPERTY_TAX_RATE_ANNUAL_PERCENT = 1.0;

// Function Prototypes
double calculate_mortgage_payment(double loan_amount, double loan_period_months, double interest_rate_annual_percent, double insurance_rate_annual_percent, double property_tax_rate_annual_percent);
void print_mortgage_payment(double payment);

// Main Function
int main(void) {
  // Calculate the mortgage payment
  double mortgage_payment = calculate_mortgage_payment(MORTGAGE_LOAN_AMOUNT, MORTGAGE_LOAN_PERIOD_MONTHS, MORTGAGE_RATE_ANNUAL_PERCENT, MORTGAGE_INSURANCE_RATE_ANNUAL_PERCENT, MORTGAGE_PROPERTY_TAX_RATE_ANNUAL_PERCENT);

  // Print the mortgage payment
  print_mortgage_payment(mortgage_payment);

  return 0;
}

// Calculate Mortgage Payment
double calculate_mortgage_payment(double loan_amount, double loan_period_months, double interest_rate_annual_percent, double insurance_rate_annual_percent, double property_tax_rate_annual_percent) {
  // Calculate the monthly interest rate
  double monthly_interest_rate = interest_rate_annual_percent / 12 / 100;

  // Calculate the monthly insurance rate
  double monthly_insurance_rate = insurance_rate_annual_percent / 12 / 100 * loan_amount;

  // Calculate the monthly property tax rate
  double monthly_property_tax_rate = property_tax_rate_annual_percent / 12 / 100 * loan_amount;

  // Calculate the monthly payment
  double monthly_payment = (monthly_interest_rate * loan_amount) / (1 - pow(1 + monthly_interest_rate, -loan_period_months)) + monthly_insurance_rate + monthly_property_tax_rate;

  // Return the monthly payment
  return monthly_payment;
}

// Print Mortgage Payment
void print_mortgage_payment(double payment) {
  printf("Your monthly mortgage payment is $%.2f\n", payment);
}