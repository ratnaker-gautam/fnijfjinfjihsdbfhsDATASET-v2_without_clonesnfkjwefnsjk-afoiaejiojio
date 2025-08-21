//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <math.h>

int main() {
  // Declare the variables
  double principal, interest, years, monthlyPayment, totalCost;

  // Get the loan details from the user
  printf("Welcome to the Sherlock Holmes Mortgage Calculator, my dear Watson.\n");
  printf("Enter the principal amount: ");
  scanf("%lf", &principal);
  printf("Enter the annual interest rate (as a percentage): ");
  scanf("%lf", &interest);
  printf("Enter the loan duration in years: ");
  scanf("%lf", &years);

  // Calculate the monthly interest rate
  interest /= 100.0;
  interest /= 12.0;

  // Calculate the monthly payment
  monthlyPayment = principal * (interest * pow((1 + interest), years * 12)) / (pow((1 + interest), years * 12) - 1);

  // Calculate the total cost of the loan
  totalCost = monthlyPayment * years * 12;

  // Print the results
  printf("\nHere are the details of your loan, my dear Watson:\n");
  printf("Monthly payment: %.2lf\n", monthlyPayment);
  printf("Total cost of the loan: %.2lf\n", totalCost);

  // Offer to investigate further
  printf("\nWould you like me to investigate the loan further, my dear Watson?\n");
  char choice;
  scanf(" %c", &choice);

  // Investigate further if the user chooses
  if (choice == 'y' || choice == 'Y') {
    // Calculate the amount of interest paid over the life of the loan
    double totalInterest = totalCost - principal;

    // Calculate the amount of principal paid over the life of the loan
    double totalPrincipal = principal;

    // Print the investigation results
    printf("\nHere is a further investigation of your loan, my dear Watson:\n");
    printf("Total interest paid: %.2lf\n", totalInterest);
    printf("Total principal paid: %.2lf\n", totalPrincipal);
  }

  return 0;
}