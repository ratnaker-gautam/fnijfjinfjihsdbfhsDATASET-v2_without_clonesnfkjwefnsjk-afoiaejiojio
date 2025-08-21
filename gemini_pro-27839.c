//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

// Elementary, my dear Watson!
#define EPSILON 0.00001

// Define the structure of a mortgage
typedef struct {
  double principal;  // The amount of money borrowed
  double interestRate;  // The annual interest rate, as a percentage
  int term;  // The number of years over which the loan is repaid
  double monthlyPayment;  // The monthly payment amount
} Mortgage;

// Calculates the monthly payment for a given mortgage
double calculateMonthlyPayment(Mortgage *mortgage) {
  double r = mortgage->interestRate / 12 / 100;  // Monthly interest rate
  double n = mortgage->term * 12;  // Number of monthly payments
  double monthlyPayment = mortgage->principal * r * pow(1 + r, n) / (pow(1 + r, n) - 1);
  return monthlyPayment;
}

// Prints the details of a given mortgage
void printMortgageDetails(Mortgage *mortgage) {
  printf("The mortgage details are as follows:\n");
  printf("Principal: $%.2f\n", mortgage->principal);
  printf("Interest rate: %.2f%%\n", mortgage->interestRate);
  printf("Term: %d years\n", mortgage->term);
  printf("Monthly payment: $%.2f\n", mortgage->monthlyPayment);
}

// Solves for the principal amount given the monthly payment, interest rate, and term
double solveForPrincipal(double monthlyPayment, double interestRate, int term) {
  double r = interestRate / 12 / 100;  // Monthly interest rate
  double n = term * 12;  // Number of monthly payments
  double principal = monthlyPayment / (r * pow(1 + r, n) / (pow(1 + r, n) - 1));
  return principal;
}

// Solves for the interest rate given the monthly payment, principal amount, and term
double solveForInterestRate(double monthlyPayment, double principal, int term) {
  double r = 0.0;  // Monthly interest rate
  double n = term * 12;  // Number of monthly payments
  double left = 0.0;  // Lower bound of interest rate
  double right = 100.0;  // Upper bound of interest rate
  while (fabs(monthlyPayment - principal * r * pow(1 + r, n) / (pow(1 + r, n) - 1)) > EPSILON) {
    if (monthlyPayment > principal * r * pow(1 + r, n) / (pow(1 + r, n) - 1)) {
      left = r;
    } else {
      right = r;
    }
    r = (left + right) / 2;
  }
  return r * 12 * 100;  // Annual interest rate, as a percentage
}

// Solves for the term given the monthly payment, principal amount, and interest rate
int solveForTerm(double monthlyPayment, double principal, double interestRate) {
  double r = interestRate / 12 / 100;  // Monthly interest rate
  double n = 0;  // Number of monthly payments
  while (fabs(monthlyPayment - principal * r * pow(1 + r, n) / (pow(1 + r, n) - 1)) > EPSILON) {
    n += 1;
  }
  return n / 12;  // Term, in years
}

// The main function
int main() {
  // Create a mortgage object
  Mortgage mortgage;

  // Get the mortgage details from the user
  printf("Enter the principal amount: ");
  scanf("%lf", &mortgage.principal);
  printf("Enter the interest rate (as a percentage): ");
  scanf("%lf", &mortgage.interestRate);
  printf("Enter the term (in years): ");
  scanf("%d", &mortgage.term);

  // Calculate the monthly payment
  mortgage.monthlyPayment = calculateMonthlyPayment(&mortgage);

  // Print the mortgage details
  printMortgageDetails(&mortgage);

  // Let the user know that the case is solved
  printf("The case is solved, my dear Watson!\n");

  return 0;
}