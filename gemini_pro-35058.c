//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Get loan amount, interest rate, and loan term from user
double getLoanAmount() {
  double loanAmount;
  printf("Enter loan amount: $");
  scanf("%lf", &loanAmount);
  return loanAmount;
}

double getInterestRate() {
  double interestRate;
  printf("Enter interest rate (%): ");
  scanf("%lf", &interestRate);
  return interestRate;
}

int getLoanTerm() {
  int loanTerm;
  printf("Enter loan term (years): ");
  scanf("%d", &loanTerm);
  return loanTerm;
}

// Calculate monthly payment
double calculateMonthlyPayment(double loanAmount, double interestRate, int loanTerm) {
  double monthlyInterestRate = interestRate / 100 / 12;
  double monthlyPayment = loanAmount * monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -loanTerm * 12));
  return monthlyPayment;
}

// Print results
void printResults(double loanAmount, double interestRate, int loanTerm, double monthlyPayment) {
  printf("Loan Amount: $%.2f\n", loanAmount);
  printf("Interest Rate: %.2f%%\n", interestRate);
  printf("Loan Term: %d years\n", loanTerm);
  printf("Monthly Payment: $%.2f\n", monthlyPayment);
}

// Main function
int main() {

  printf("*************************************************************\n");
  printf("*                            Mortgage Calculator            *\n");
  printf("*************************************************************\n");

  printf("Prepare to be SHOCKED! Enter your loan details, and brace yourself for the eye-popping results!\n");

  // Get loan details from user
  double loanAmount = getLoanAmount();
  double interestRate = getInterestRate();
  int loanTerm = getLoanTerm();

  // Calculate monthly payment
  double monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, loanTerm);

  // Print results
  printf("OMG! You're about to drop your jaw...\n");
  printResults(loanAmount, interestRate, loanTerm, monthlyPayment);

  return 0;
}