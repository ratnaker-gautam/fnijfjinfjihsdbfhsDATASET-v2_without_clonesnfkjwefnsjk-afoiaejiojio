//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: artistic
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
   // Initialize variables
   double mortgageAmount, downPayment, interestRate, monthlyPayment, totalCost;
   int numYears;
   char choice;

   // Get user input for mortgage amount, down payment, and interest rate
   printf("Enter the mortgage amount: ");
   scanf("%lf", &mortgageAmount);
   printf("Enter the down payment: ");
   scanf("%lf", &downPayment);
   printf("Enter the interest rate: ");
   scanf("%lf", &interestRate);

   // Calculate monthly payment
   monthlyPayment = (mortgageAmount - downPayment) * (interestRate / 12) / (1 - pow(1 + interestRate / 12, -12 * numYears));

   // Get user input for number of years
   printf("Enter the number of years: ");
   scanf("%d", &numYears);

   // Calculate total cost of mortgage
   totalCost = monthlyPayment * 12 * numYears;

   // Display results
   printf("\nMonthly Payment: $%.2f\n", monthlyPayment);
   printf("Total Cost of Mortgage: $%.2f\n", totalCost);

   // Ask user if they want to save results to a file
   printf("\nDo you want to save the results to a file? (y/n): ");
   scanf(" %c", &choice);

   if (choice == 'y' || choice == 'Y') {
      FILE *fp;
      fp = fopen("mortgage_results.txt", "w");

      fprintf(fp, "Mortgage Amount: $%.2f\n", mortgageAmount);
      fprintf(fp, "Down Payment: $%.2f\n", downPayment);
      fprintf(fp, "Interest Rate: %.2f%%\n", interestRate * 100);
      fprintf(fp, "Number of Years: %d\n", numYears);
      fprintf(fp, "Monthly Payment: $%.2f\n", monthlyPayment);
      fprintf(fp, "Total Cost of Mortgage: $%.2f\n", totalCost);

      fclose(fp);
      printf("\nResults saved to mortgage_results.txt\n");
   }

   return 0;
}