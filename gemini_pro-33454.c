//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int years) {
  double monthlyRate = interestRate / 12.0;
  double powResult = pow(1 + monthlyRate, years * 12);
  double monthlyPayment = principal * monthlyRate * powResult / (powResult - 1);
  return monthlyPayment;
}

// Print amortization schedule
void printAmortizationSchedule(double principal, double interestRate, int years, double monthlyPayment) {
  // Calculate remaining balance and interest paid for each month
  double remainingBalance = principal;
  double totalInterestPaid = 0.0;
  for (int i = 0; i < years * 12; i++) {
    double monthlyInterestPaid = remainingBalance * interestRate / 12.0;
    double monthlyPrincipalPaid = monthlyPayment - monthlyInterestPaid;
    remainingBalance -= monthlyPrincipalPaid;
    totalInterestPaid += monthlyInterestPaid;

    // Print month, payment, principal, interest, and remaining balance
    printf("Month %d: Payment %.2f | Principal %.2f | Interest %.2f | Remaining Balance %.2f\n", i + 1, monthlyPayment, monthlyPrincipalPaid, monthlyInterestPaid, remainingBalance);
  }

  // Print total interest paid
  printf("Total Interest Paid: %.2f\n", totalInterestPaid);
}

// Function to handle error checking and user input
int main() {
  // Declare and initialize variables
  double principal = 0.0;
  double interestRate = 0.0;
  int years = 0;

  // Get user input
  printf("Enter the loan amount: ");
  scanf("%lf", &principal);

  printf("Enter the annual interest rate (as a percentage): ");
  scanf("%lf", &interestRate);

  printf("Enter the loan term in years: ");
  scanf("%d", &years);

  // Check if interest rate is valid
  if (interestRate <= 0) {
    printf("Error: Interest rate must be greater than 0.\n");
    return 1;
  }

  // Convert interest rate to monthly rate
  double monthlyInterestRate = interestRate / 1200.0;

  // Calculate monthly payment
  double monthlyPayment = calculateMonthlyPayment(principal, monthlyInterestRate, years);

  // Print amortization schedule
  printf("Amortization Schedule:\n");
  printAmortizationSchedule(principal, monthlyInterestRate, years, monthlyPayment);

  return 0;
}