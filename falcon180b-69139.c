//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
   // Define variables
   float principal, rate, time, payment, interest, total_interest;
   char choice;
   int i;

   // Initialize variables
   principal = 0;
   rate = 0;
   time = 0;
   payment = 0;
   interest = 0;
   total_interest = 0;

   // Get user input for principal, rate, and time
   printf("Enter the principal amount: ");
   scanf("%f", &principal);

   printf("Enter the interest rate (in percentage): ");
   scanf("%f", &rate);

   printf("Enter the time period (in years): ");
   scanf("%f", &time);

   // Calculate monthly rate
   rate = rate / 1200;

   // Calculate total interest
   total_interest = principal * rate * time;

   // Calculate monthly payment
   payment = (principal * rate) / (1 - pow(1 + rate, -time * 12));

   // Display results
   printf("\nMonthly Payment: $%.2f\n", payment);
   printf("Total Interest: $%.2f\n", total_interest);

   // Ask user if they want to run the calculation again
   do {
      printf("\nDo you want to run the calculation again? (y/n): ");
      scanf(" %c", &choice);
      if (tolower(choice) == 'y') {
         // Reset variables
         principal = 0;
         rate = 0;
         time = 0;
         payment = 0;
         interest = 0;
         total_interest = 0;

         // Get user input for principal, rate, and time
         printf("Enter the principal amount: ");
         scanf("%f", &principal);

         printf("Enter the interest rate (in percentage): ");
         scanf("%f", &rate);

         printf("Enter the time period (in years): ");
         scanf("%f", &time);

         // Calculate monthly rate
         rate = rate / 1200;

         // Calculate total interest
         total_interest = principal * rate * time;

         // Calculate monthly payment
         payment = (principal * rate) / (1 - pow(1 + rate, -time * 12));

         // Display results
         printf("\nMonthly Payment: $%.2f\n", payment);
         printf("Total Interest: $%.2f\n", total_interest);
      } else {
         printf("\nExiting program...\n");
      }
   } while (tolower(choice) == 'y');

   return 0;
}