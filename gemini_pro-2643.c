//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mortgage calculator configuration options
#define MIN_LOAN_AMOUNT 10000
#define MAX_LOAN_AMOUNT 1000000
#define MIN_INTEREST_RATE 1
#define MAX_INTEREST_RATE 10
#define MIN_LOAN_TERM 1
#define MAX_LOAN_TERM 30

// Define the mortgage calculator functions
double calculateMonthlyPayment(double loanAmount, double interestRate, int loanTerm);
void printMortgageDetails(double loanAmount, double interestRate, int loanTerm, double monthlyPayment);

// Define the main function
int main() {
  // Get the loan amount from the user
  double loanAmount;
  printf("Enter the loan amount: ");
  scanf("%lf", &loanAmount);

  // Validate the loan amount
  if (loanAmount < MIN_LOAN_AMOUNT || loanAmount > MAX_LOAN_AMOUNT) {
    printf("Invalid loan amount. Please enter a value between %d and %d.\n", MIN_LOAN_AMOUNT, MAX_LOAN_AMOUNT);
    return 1;
  }

  // Get the interest rate from the user
  double interestRate;
  printf("Enter the interest rate: ");
  scanf("%lf", &interestRate);

  // Validate the interest rate
  if (interestRate < MIN_INTEREST_RATE || interestRate > MAX_INTEREST_RATE) {
    printf("Invalid interest rate. Please enter a value between %d and %d.\n", MIN_INTEREST_RATE, MAX_INTEREST_RATE);
    return 1;
  }

  // Get the loan term from the user
  int loanTerm;
  printf("Enter the loan term (in years): ");
  scanf("%d", &loanTerm);

  // Validate the loan term
  if (loanTerm < MIN_LOAN_TERM || loanTerm > MAX_LOAN_TERM) {
    printf("Invalid loan term. Please enter a value between %d and %d.\n", MIN_LOAN_TERM, MAX_LOAN_TERM);
    return 1;
  }

  // Calculate the monthly payment
  double monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, loanTerm);

  // Print the mortgage details
  printMortgageDetails(loanAmount, interestRate, loanTerm, monthlyPayment);

  return 0;
}

// Define the calculateMonthlyPayment function
double calculateMonthlyPayment(double loanAmount, double interestRate, int loanTerm) {
  // Convert the interest rate to a monthly rate
  double monthlyInterestRate = interestRate / 1200;

  // Calculate the monthly payment
  double monthlyPayment = loanAmount * monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -loanTerm * 12));

  return monthlyPayment;
}

// Define the printMortgageDetails function
void printMortgageDetails(double loanAmount, double interestRate, int loanTerm, double monthlyPayment) {
  // Print the loan amount
  printf("Loan amount: $%.2f\n", loanAmount);

  // Print the interest rate
  printf("Interest rate: %.2f%%\n", interestRate);

  // Print the loan term
  printf("Loan term: %d years\n", loanTerm);

  // Print the monthly payment
  printf("Monthly payment: $%.2f\n", monthlyPayment);
}