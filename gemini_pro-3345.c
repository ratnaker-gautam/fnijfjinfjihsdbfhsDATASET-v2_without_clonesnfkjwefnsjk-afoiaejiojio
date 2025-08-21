//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: curious
// A mortgage calculator with a touch of whimsy and wonder

#include <stdio.h>
#include <math.h>

int main() {
  // Welcome the user to the whimsical world of mortgage calculation
  printf("Welcome to the Mortgage Marvelorium, where dreams take shape and numbers dance!\n");
  printf("Let us embark on a magical journey to unravel the mysteries of homeownership.\n\n");

  // Gather the user's financial incantations
  printf("Enter the principal amount, the sum you desire to borrow: ");
  double principal;
  scanf("%lf", &principal);

  printf("Now, tell us the interest rate, the magical elixir that transforms your loan: ");
  double interestRate;
  scanf("%lf", &interestRate);

  printf("And finally, the loan term, the duration of your financial adventure: ");
  int loanTerm;
  scanf("%d", &loanTerm);

  // Convert the interest rate from a percentage to a decimal
  interestRate /= 100.0;

  // Calculate the monthly payment, the enchanted key to unlocking homeownership
  double monthlyPayment = principal * (interestRate * pow(1 + interestRate, loanTerm)) /
                          (pow(1 + interestRate, loanTerm) - 1);

  // Reveal the monthly payment with a flourish of curiosity
  printf("\nBehold! Your monthly payment, the shimmering gateway to your dream home: $%.2f\n",
         monthlyPayment);

  // Calculate the total amount paid over the loan term, the grand tapestry of your financial journey
  double totalPaid = monthlyPayment * loanTerm * 12;

  // Share the total amount paid with a touch of intrigue
  printf("Over the enchanting span of your loan, you shall weave a tapestry of payments totaling: $%.2f\n",
         totalPaid);

  // Calculate the total interest paid, the shimmering treasure you bestow upon the lender
  double totalInterest = totalPaid - principal;

  // Unveil the total interest paid with a hint of awe
  printf("And hark! The shimmering treasure of interest paid: $%.2f\n", totalInterest);

  // Conclude the journey with a sprinkle of wisdom
  printf("\nMay this mortgage calculator be your guiding star, illuminating the path to your financial dreams. Farewell, seeker of homeownership, and may your journey be filled with wonder and fulfillment!\n");

  return 0;
}