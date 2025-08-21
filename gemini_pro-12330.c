//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: genius
#include <stdio.h>
#include <math.h>

// Define the constants
#define MONTHS_IN_YEAR 12
#define PERCENT_AS_DECIMAL 100

// Declare the functions
double calculatePayment(double principal, double interestRate, int loanTerm);
void printResults(double payment, int loanTerm);

int main() {
  // Declare the variables
  double principal;
  double interestRate;
  int loanTerm;

  // Get the user input
  printf("Enter the loan amount: ");
  scanf("%lf", &principal);

  printf("Enter the interest rate (in percent): ");
  scanf("%lf", &interestRate);

  printf("Enter the loan term (in years): ");
  scanf("%d", &loanTerm);

  // Calculate the monthly payment
  double payment = calculatePayment(principal, interestRate, loanTerm);

  // Print the results
  printResults(payment, loanTerm);

  return 0;
}

// Define the functions
double calculatePayment(double principal, double interestRate, int loanTerm) {
  // Convert the interest rate to a decimal
  interestRate = interestRate / PERCENT_AS_DECIMAL;

  // Calculate the monthly payment
  double payment = (principal * interestRate) / (1 - pow(1 + interestRate, -loanTerm * MONTHS_IN_YEAR));

  return payment;
}

void printResults(double payment, int loanTerm) {
  // Print the monthly payment
  printf("The monthly payment is: $%.2f\n", payment);

  // Print the total amount paid
  double totalPaid = payment * loanTerm * MONTHS_IN_YEAR;
  printf("The total amount paid is: $%.2f\n", totalPaid);
}