//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: shape shifting
#include <stdio.h>
#include <math.h>

int main() {
  double loanAmount, interestRate, monthlyPayment, totalPayment, totalInterest;
  int numOfPayments, years;
  
  // Initialize variables
  loanAmount = 0;
  interestRate = 0;
  monthlyPayment = 0;
  totalPayment = 0;
  totalInterest = 0;
  numOfPayments = 0;
  years = 0;
  
  // Prompt user for loan amount
  printf("Enter the loan amount: ");
  scanf("%lf", &loanAmount);
  
  // Prompt user for interest rate
  printf("Enter the interest rate: ");
  scanf("%lf", &interestRate);
  
  // Prompt user for number of payments per year
  printf("Enter the number of payments per year: ");
  scanf("%d", &numOfPayments);
  
  // Prompt user for number of years
  printf("Enter the number of years: ");
  scanf("%d", &years);
  
  // Calculate monthly interest rate
  interestRate = interestRate / 100 / 12;
  
  // Calculate total number of payments
  numOfPayments = numOfPayments * years;
  
  // Calculate monthly payment
  monthlyPayment = (loanAmount * interestRate) / (1 - pow(1 + interestRate, -numOfPayments));
  
  // Calculate total payment
  totalPayment = monthlyPayment * numOfPayments;
  
  // Calculate total interest
  totalInterest = totalPayment - loanAmount;
  
  // Print results
  printf("Monthly Payment: $%.2f\n", monthlyPayment);
  printf("Total Payment: $%.2f\n", totalPayment);
  printf("Total Interest: $%.2f\n", totalInterest);
  
  return 0;
}