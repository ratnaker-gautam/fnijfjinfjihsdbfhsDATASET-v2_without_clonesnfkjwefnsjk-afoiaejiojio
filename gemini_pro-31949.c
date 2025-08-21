//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>

// Constants
#define MONTHS_PER_YEAR 12

// Function to calculate monthly payment
double calcMonthlyPayment(double loanAmount, double interestRate, int loanTerm)
{
  // Calculate monthly interest rate
  double monthlyInterestRate = interestRate / MONTHS_PER_YEAR;

  // Calculate number of months in loan term
  int numMonths = loanTerm * MONTHS_PER_YEAR;

  // Calculate monthly payment
  double monthlyPayment = (loanAmount * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numMonths));

  return monthlyPayment;
}

// Function to print mortgage summary
void printMortgageSummary(double loanAmount, double interestRate, int loanTerm, double monthlyPayment)
{
  // Calculate total interest paid
  double totalInterestPaid = (monthlyPayment * loanTerm * MONTHS_PER_YEAR) - loanAmount;

  // Print mortgage summary
  printf("Loan Amount: $%.2f\n", loanAmount);
  printf("Interest Rate: %.2f%%\n", interestRate * 100);
  printf("Loan Term: %d years\n", loanTerm);
  printf("Monthly Payment: $%.2f\n", monthlyPayment);
  printf("Total Interest Paid: $%.2f\n", totalInterestPaid);
}

// Main function
int main()
{
  // Declare variables
  double loanAmount;
  double interestRate;
  int loanTerm;

  // Get user input
  printf("Enter loan amount: ");
  scanf("%lf", &loanAmount);

  printf("Enter interest rate (as a percentage): ");
  scanf("%lf", &interestRate);

  printf("Enter loan term (in years): ");
  scanf("%d", &loanTerm);

  // Calculate monthly payment
  double monthlyPayment = calcMonthlyPayment(loanAmount, interestRate, loanTerm);

  // Print mortgage summary
  printMortgageSummary(loanAmount, interestRate, loanTerm, monthlyPayment);

  return 0;
}