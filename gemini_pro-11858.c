//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  // Declare variables
  double principal, interest, years, monthlyPayment;
  double balance, totalInterest, totalCost;

  // Get user input
  printf("Enter the principal amount: ");
  scanf("%lf", &principal);
  printf("Enter the interest rate (in %%): ");
  scanf("%lf", &interest);
  printf("Enter the loan term (in years): ");
  scanf("%lf", &years);

  // Convert interest rate to monthly rate
  interest /= 100.0;
  interest /= 12.0;

  // Calculate monthly payment
  monthlyPayment = principal * (interest * pow((1 + interest), years)) / (pow((1 + interest), years) - 1);

  // Print monthly payment
  printf("Your monthly payment is: $%.2f\n", monthlyPayment);

  // Create a table to show the balance, interest, and principal paid each month
  printf("\nMonth\tBalance\tInterest\tPrincipal\tTotal Cost\n");

  // Initialize variables
  balance = principal;
  totalInterest = 0.0;
  totalCost = 0.0;

  // Loop through each month
  for (int i = 1; i <= years * 12; i++) {
    // Calculate interest paid this month
    double interestPaid = balance * interest;

    // Calculate principal paid this month
    double principalPaid = monthlyPayment - interestPaid;

    // Calculate new balance
    balance -= principalPaid;

    // Calculate total interest paid so far
    totalInterest += interestPaid;

    // Calculate total cost of the loan so far
    totalCost += monthlyPayment;

    // Print the results for this month
    printf("%d\t$%.2f\t$%.2f\t$%.2f\t$%.2f\n", i, balance, interestPaid, principalPaid, totalCost);
  }

  // Print the total cost of the loan
  printf("\nThe total cost of the loan is: $%.2f\n", totalCost);

  return 0;
}