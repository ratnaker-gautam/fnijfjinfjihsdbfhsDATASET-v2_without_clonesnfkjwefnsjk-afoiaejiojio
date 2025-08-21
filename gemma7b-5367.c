//Gemma-7B DATASET v1.0 Category: Mortgage Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

int main() {
  float principal, interestRate, years;
  int payments, prePayment, loanType;
  float monthlyPayment, totalPayment, interestCharge;

  printf("Welcome to the C Mortgage Calculator!\n");

  // Get the loan type
  printf("Please select a loan type:\n");
  printf("1. Fixed-rate\n");
  printf("2. Adjustable-rate\n");
  scanf("%d", &loanType);

  // Get the principal
  printf("Enter the loan amount: ");
  scanf("%f", &principal);

  // Get the interest rate
  printf("Enter the interest rate (as a decimal): ");
  scanf("%f", &interestRate);

  // Get the number of years
  printf("Enter the number of years: ");
  scanf("%f", &years);

  // Calculate the number of payments
  payments = years * 12;

  // Calculate the prepayment
  prePayment = principal * 0.2;

  // Calculate the monthly payment
  monthlyPayment = principal * interestRate / (1 - pow(1 + interestRate / 12, -payments));

  // Calculate the total payment
  totalPayment = monthlyPayment * payments;

  // Calculate the interest charge
  interestCharge = totalPayment - principal;

  // Print the results
  printf("--------------------------------------------------------\n");
  printf("Loan Summary:\n");
  printf("Principal: $%.2f\n", principal);
  printf("Interest Rate: %.2f%\n", interestRate);
  printf("Number of Years: %.2f\n", years);
  printf("Number of Payments: %d\n", payments);
  printf("Prepayment: $%.2f\n", prePayment);
  printf("Monthly Payment: $%.2f\n", monthlyPayment);
  printf("Total Payment: $%.2f\n", totalPayment);
  printf("Interest Charge: $%.2f\n", interestCharge);
  printf("--------------------------------------------------------\n");

  return 0;
}