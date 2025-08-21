//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: peaceful
#include <stdio.h>
#include <math.h>

#define MONTHS_PER_YEAR 12

// Calculate the monthly payment for a mortgage.
double calculateMonthlyPayment(double principal, double interestRate, int years) {
  // Convert the interest rate to a monthly rate.
  double monthlyInterestRate = interestRate / MONTHS_PER_YEAR;

  // Calculate the number of months in the loan term.
  int months = years * MONTHS_PER_YEAR;

  // Calculate the monthly payment using the formula:
  // payment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -months))
  double payment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -months));

  return payment;
}

// Print a table of monthly payments for a range of loan amounts.
void printMonthlyPayments(double principal, double interestRates[], int years) {
  // Loop through the range of loan amounts.
  for (int i = 0; i < sizeof(interestRates) / sizeof(double); i++) {
    // Calculate the monthly payment for the current loan amount.
    double monthlyPayment = calculateMonthlyPayment(principal, interestRates[i], years);

    // Print the monthly payment for the current loan amount.
    printf("Monthly payment for a $%.2f loan at %.2f%% interest for %d years: $%.2f\n", principal, interestRates[i], years, monthlyPayment);
  }
}

int main() {
  // Define the range of loan amounts.
  double principals[] = {100000.0, 200000.0, 300000.0};

  // Define the range of interest rates.
  double interestRates[] = {3.0, 4.0, 5.0};

  // Define the loan term.
  int years = 30;

  // Print a header for the table of monthly payments.
  printf("Monthly Payments for Different Loan Amounts and Interest Rates\n");
  printf("------------------------------------------------------\n");

  // Loop through the range of loan amounts.
  for (int i = 0; i < sizeof(principals) / sizeof(double); i++) {
    // Print a table of monthly payments for the current loan amount.
    printMonthlyPayments(principals[i], interestRates, years);

    // Print a newline character to separate the tables for different loan amounts.
    printf("\n");
  }

  return 0;
}