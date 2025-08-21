//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>

#define MORTGAGE_TERM_YEARS 15
#define MORTGAGE_TERM_MONTHS (MORTGAGE_TERM_YEARS * 12)
#define PERCENTAGE_DENOMINATOR 100.0

// Function to calculate the monthly payment of a mortgage
double calculateMonthlyPayment(double principal, double interestRate, int term) {
  // Convert the interest rate from a percentage to a decimal
  double monthlyInterestRate = interestRate / PERCENTAGE_DENOMINATOR / 12;

  // Calculate the monthly payment
  double monthlyPayment = principal * monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -term));

  return monthlyPayment;
}

// Function to calculate the total amount of interest paid over the life of a mortgage
double calculateTotalInterestPaid(double principal, double interestRate, int term) {
  // Calculate the monthly payment
  double monthlyPayment = calculateMonthlyPayment(principal, interestRate, term);

  // Calculate the total amount of interest paid over the life of the mortgage
  double totalInterestPaid = (monthlyPayment * term) - principal;

  return totalInterestPaid;
}

// Function to print the results of the mortgage calculation
void printResults(double principal, double interestRate, int term, double monthlyPayment, double totalInterestPaid) {
  // Print the principal, interest rate, and term of the mortgage
  printf("Principal: $%.2f\n", principal);
  printf("Interest rate: %.2f%%\n", interestRate);
  printf("Term: %d years\n", term);

  // Print the monthly payment and the total amount of interest paid over the life of the mortgage
  printf("Monthly payment: $%.2f\n", monthlyPayment);
  printf("Total interest paid: $%.2f\n", totalInterestPaid);
}

int main() {
  // Get the principal, interest rate, and term of the mortgage from the user
  double principal;
  double interestRate;
  int term;

  printf("Enter the principal amount: ");
  scanf("%lf", &principal);

  printf("Enter the interest rate: ");
  scanf("%lf", &interestRate);

  printf("Enter the term of the mortgage (in years): ");
  scanf("%d", &term);

  // Calculate the monthly payment and the total amount of interest paid over the life of the mortgage
  double monthlyPayment = calculateMonthlyPayment(principal, interestRate, term);
  double totalInterestPaid = calculateTotalInterestPaid(principal, interestRate, term);

  // Print the results of the mortgage calculation
  printResults(principal, interestRate, term, monthlyPayment, totalInterestPaid);

  return 0;
}