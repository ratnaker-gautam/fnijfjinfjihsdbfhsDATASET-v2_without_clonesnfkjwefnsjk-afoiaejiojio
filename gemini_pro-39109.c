//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: inquisitive
#include <stdio.h>
#include <math.h>
#include <string.h>

int main() {

  // Initialize variables
  double loanAmount, interestRate, monthlyPayment;
  int loanTerm;  //  in years - we convert to months when needed inside the program

  // Prompt the user for input
  printf("Welcome! Let's calculate your mortgage payments.\n");
  printf("Please enter the following information:\n");

  // Loan amount
  printf("Loan amount ($): ");
  scanf("%lf", &loanAmount);
  if(loanAmount <= 0) {
    printf("Error: Please enter a valid loan amount.\n");
    return 1;
  }

  // Interest rate
  printf("Interest rate (%): ");
  scanf("%lf", &interestRate);
  if(interestRate <= 0 || interestRate > 100) {
    printf("Error: Please enter a valid interest rate.\n");
    return 1;
  }

  interestRate /= 1200;  // Convert annual interest rate to monthly rate

  // Loan term
  printf("Loan term (years): ");
  scanf("%d", &loanTerm);
  loanTerm *= 12;    // Convert years to months

  // Calculate the monthly payment using the formula
  monthlyPayment = loanAmount * (interestRate * pow(1 + interestRate, loanTerm)) / (pow(1 + interestRate, loanTerm) - 1);

    // Print the results
  printf("\nYour monthly payment is $%.2f.\n", monthlyPayment);

  // Ask the user if they want to calculate another mortgage payment
  printf("\nWould you like to calculate another mortgage payment? (y/n): ");
  char choice;
  scanf(" %c", &choice);

  // Handle the user's choice
  if (choice == 'y' || choice == 'Y') {
    // Clear the input buffer
    fflush(stdin);

    // Restart the program
    return main();
  } else {
    // Exit the program
    printf("Thank you for using our mortgage calculator.\n");

    printf("Press any key to exit.\n");
    getchar();
    return 0;
  }
}