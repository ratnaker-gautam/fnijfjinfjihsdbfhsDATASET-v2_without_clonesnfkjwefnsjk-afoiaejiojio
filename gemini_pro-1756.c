//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define MONTHS_IN_YEAR 12

// Function prototypes
double calculateMonthlyPayment(double principal, double interestRate, int numYears);
void printPaymentSchedule(double principal, double interestRate, int numYears);

// Main function
int main() {
  // Get user input
  double principal;
  printf("Enter the principal amount: ");
  scanf("%lf", &principal);

  double interestRate;
  printf("Enter the annual interest rate (as a percentage): ");
  scanf("%lf", &interestRate);

  int numYears;
  printf("Enter the number of years: ");
  scanf("%d", &numYears);

  // Calculate the monthly payment
  double monthlyPayment = calculateMonthlyPayment(principal, interestRate, numYears);

  // Print the payment schedule
  printPaymentSchedule(principal, interestRate, numYears);

  return 0;
}

// Function to calculate the monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int numYears) {
  // Convert the annual interest rate to a monthly interest rate
  double monthlyInterestRate = interestRate / MONTHS_IN_YEAR / 100;

  // Calculate the number of months in the loan
  int numMonths = numYears * MONTHS_IN_YEAR;

  // Calculate the monthly payment
  double monthlyPayment = principal * monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -numMonths));

  return monthlyPayment;
}

// Function to print the payment schedule
void printPaymentSchedule(double principal, double interestRate, int numYears) {
  // Calculate the monthly payment
  double monthlyPayment = calculateMonthlyPayment(principal, interestRate, numYears);

  // Print the header
  printf("Payment Schedule\n");
  printf("--------------------\n");
  printf("Month | Payment | Interest | Principal | Balance\n");

  // Calculate the remaining balance
  double remainingBalance = principal;

  // Loop through each month
  for (int i = 1; i <= numYears * MONTHS_IN_YEAR; i++) {
    // Calculate the interest paid this month
    double interestPaid = remainingBalance * interestRate / MONTHS_IN_YEAR / 100;

    // Calculate the principal paid this month
    double principalPaid = monthlyPayment - interestPaid;

    // Calculate the remaining balance
    remainingBalance -= principalPaid;

    // Print the payment schedule
    printf("%-6d | $%-8.2f | $%-8.2f | $%-8.2f | $%-8.2f\n", i, monthlyPayment, interestPaid, principalPaid, remainingBalance);
  }
}