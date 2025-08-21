//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: imaginative
#include <stdio.h>
#include <math.h>

int main() {

  // Welcome the user to the Enchanted Mortgage Calculator!
  printf("Welcome to the Enchanted Mortgage Calculator!\n");
  printf("Where dreams of homeownership take flight...\n\n");

  // Gather the user's loan amount, interest rate, and loan term.
  double loanAmount;
  double interestRate;
  int loanTerm;

  printf("Enter the amount of your loan:\n");
  scanf("%lf", &loanAmount);

  printf("Enter the annual interest rate (e.g., 5.5 for 5.5%):\n");
  scanf("%lf", &interestRate);

  interestRate /= 100;  // Convert the interest rate from a percentage to a decimal.

  printf("Enter the term of your loan (in years):\n");
  scanf("%d", &loanTerm);

  // Calculate the monthly payment using the formula:
  // M = P * (r * (1 + r)^n) / ((1 + r)^n - 1)
  // where:
  //   M is the monthly payment
  //   P is the loan amount
  //   r is the monthly interest rate (interestRate / 12)
  //   n is the number of months in the loan term (loanTerm * 12)

  double monthlyInterestRate = interestRate / 12;
  double numberOfMonths = loanTerm * 12;

  double monthlyPayment = loanAmount * (monthlyInterestRate * pow(1 + monthlyInterestRate, numberOfMonths)) / (pow(1 + monthlyInterestRate, numberOfMonths) - 1);

  // Calculate the total amount of interest paid over the life of the loan.
  double totalInterestPaid = monthlyPayment * numberOfMonths - loanAmount;

  // Display the results to the user.
  printf("\nCongratulations! Here's a summary of your Enchanted Mortgage:\n\n");
  printf("Loan Amount: $%.2f\n", loanAmount);
  printf("Annual Interest Rate: %.2f%%\n", interestRate * 100);
  printf("Loan Term: %d years\n", loanTerm);
  printf("Monthly Payment: $%.2f\n", monthlyPayment);
  printf("Total Interest Paid: $%.2f\n", totalInterestPaid);

  return 0;
}