//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: random
#include <stdio.h>
#include <math.h>

// a M O R T G A G E   C A L C U L A T O R   E X A M P L E   I N   C

// define the constants
#define MONTHS_PER_YEAR 12

// define the function prototypes
double calculateMonthlyPayment(double principal, double interestRate, int loanTerm);
void printPaymentSchedule(double principal, double interestRate, int loanTerm, double monthlyPayment);

// the main function
int main() {
  // declare the variables
  double principal;
  double interestRate;
  int loanTerm;

  // get the input from the user
  printf("Enter the loan amount: ");
  scanf("%lf", &principal);
  printf("Enter the annual interest rate (as a percentage): ");
  scanf("%lf", &interestRate);
  printf("Enter the loan term (in years): ");
  scanf("%d", &loanTerm);

  // calculate the monthly payment
  double monthlyPayment = calculateMonthlyPayment(principal, interestRate, loanTerm);

  // print the payment schedule
  printf("\nPayment Schedule:\n");
  printf("-----------------------------------------\n");
  printf("Month\t\tPrincipal\t\tInterest\t\tBalance\n");
  printf("-----------------------------------------\n");
  printPaymentSchedule(principal, interestRate, loanTerm, monthlyPayment);

  return 0;
}

// the function to calculate the monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int loanTerm) {
  // convert the interest rate to a monthly rate
  double monthlyInterestRate = interestRate / MONTHS_PER_YEAR / 100;

  // calculate the monthly payment
  double monthlyPayment = principal * monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -loanTerm * MONTHS_PER_YEAR));

  return monthlyPayment;
}

// the function to print the payment schedule
void printPaymentSchedule(double principal, double interestRate, int loanTerm, double monthlyPayment) {
  // convert the interest rate to a monthly rate
  double monthlyInterestRate = interestRate / MONTHS_PER_YEAR / 100;

  // calculate the balance for each month
  double balance = principal;
  for (int i = 1; i <= loanTerm * MONTHS_PER_YEAR; i++) {
    // calculate the interest for the month
    double interest = balance * monthlyInterestRate;

    // calculate the principal for the month
    double principal = monthlyPayment - interest;

    // calculate the new balance
    balance -= principal;

    // print the payment schedule for the month
    printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\n", i, principal, interest, balance);
  }
}