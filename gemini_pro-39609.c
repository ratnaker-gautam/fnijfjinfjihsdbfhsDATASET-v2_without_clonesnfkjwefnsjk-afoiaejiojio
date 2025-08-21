//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: decentralized
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Structure to store mortgage details
typedef struct {
  double principal;
  double interest_rate;
  int term_years;
  int term_months;
} Mortgage;

// Calculates the monthly payment for a given mortgage
double calculate_monthly_payment(Mortgage *mortgage) {
  double monthly_interest_rate = mortgage->interest_rate / 12;
  int total_months = (mortgage->term_years * 12) + mortgage->term_months;
  double monthly_payment = (monthly_interest_rate * mortgage->principal) /
                           (1 - pow(1 + monthly_interest_rate, -total_months));
  return monthly_payment;
}

// Prints a mortgage amortization schedule
void print_amortization_schedule(Mortgage *mortgage) {
  double monthly_payment = calculate_monthly_payment(mortgage);

  printf("%20s%20s%20s%20s%20s\n", "Month", "Beginning Balance", "Payment", "Interest", "Principal");

  double balance = mortgage->principal;
  for (int i = 1; i <= (mortgage->term_years * 12) + mortgage->term_months; i++) {
    double monthly_interest = round(balance * mortgage->interest_rate / 12);
    double monthly_principal = round(monthly_payment - monthly_interest);
    balance -= monthly_principal;

    printf("%20d%20.2f%20.2f%20.2f%20.2f\n", i, balance, monthly_payment, monthly_interest, monthly_principal);
  }
}

// Main function
int main() {
  // Get the mortgage details from the user
  Mortgage mortgage;
  printf("Enter the loan amount: ");
  scanf("%lf", &mortgage.principal);
  printf("Enter the interest rate (%%): ");
  scanf("%lf", &mortgage.interest_rate);
  printf("Enter the loan term (years): ");
  scanf("%d", &mortgage.term_years);
  printf("Enter the loan term (months): ");
  scanf("%d", &mortgage.term_months);

  // Calculate the monthly payment
  double monthly_payment = calculate_monthly_payment(&mortgage);

  // Print the mortgage details
  printf("\nMortgage Details:\n");
  printf("Principal: %.2f\n", mortgage.principal);
  printf("Interest rate: %.2f%%\n", mortgage.interest_rate);
  printf("Term: %d years, %d months\n", mortgage.term_years, mortgage.term_months);
  printf("Monthly payment: %.2f\n", monthly_payment);

  // Print the amortization schedule
  printf("\nAmortization Schedule:\n");
  print_amortization_schedule(&mortgage);

  return 0;
}