//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: peaceful
#include <stdio.h>
#include <math.h>

// Define the constants used in the program
#define LOAN_TERM 30 // The number of years for the loan
#define INTEREST_RATE 0.05 // The annual interest rate (5%)
#define STARTING_BALANCE 100000 // The initial loan balance

// Define the function to calculate the monthly payment
double calculateMonthlyPayment(double balance, double interestRate, int term) {
  // Calculate the monthly interest rate
  double monthlyInterestRate = interestRate / 12;

  // Calculate the number of months in the loan term
  int numMonths = term * 12;

  // Calculate the monthly payment
  double monthlyPayment = balance * (monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -numMonths)));

  // Return the monthly payment
  return monthlyPayment;
}

// Define the function to print the amortization schedule
void printAmortizationSchedule(double balance, double monthlyPayment, int term) {
  // Calculate the number of months in the loan term
  int numMonths = term * 12;

  // Print the header for the amortization schedule
  printf("Month | Beginning Balance | Monthly Payment | Interest Paid | Principal Paid | Ending Balance\n");

  // Iterate over each month in the loan term
  for (int i = 0; i < numMonths; i++) {
    // Calculate the beginning balance for the month
    double beginningBalance = balance;

    // Calculate the monthly interest paid
    double monthlyInterestPaid = beginningBalance * (INTEREST_RATE / 12);

    // Calculate the monthly principal paid
    double monthlyPrincipalPaid = monthlyPayment - monthlyInterestPaid;

    // Calculate the ending balance for the month
    double endingBalance = beginningBalance - monthlyPrincipalPaid;

    // Print the amortization schedule for the month
    printf("%d | $%.2f | $%.2f | $%.2f | $%.2f | $%.2f\n", i + 1, beginningBalance, monthlyPayment, monthlyInterestPaid, monthlyPrincipalPaid, endingBalance);

    // Update the balance for the next month
    balance = endingBalance;
  }
}

// Define the main function
int main() {
  // Calculate the monthly payment
  double monthlyPayment = calculateMonthlyPayment(STARTING_BALANCE, INTEREST_RATE, LOAN_TERM);

  // Print the monthly payment
  printf("The monthly payment is $%.2f\n", monthlyPayment);

  // Print the amortization schedule
  printAmortizationSchedule(STARTING_BALANCE, monthlyPayment, LOAN_TERM);

  // Return 0 to indicate successful execution
  return 0;
}