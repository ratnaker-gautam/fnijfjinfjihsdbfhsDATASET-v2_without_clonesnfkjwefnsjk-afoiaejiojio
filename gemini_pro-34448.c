//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

int main() {
  int principal, years, choice;
  float interest, payment, total_interest, total_payment;

  // Welcome message
  printf("Welcome to the Post-Apocalyptic Mortgage Calculator!\n");
  printf("Enter your principal amount (in caps): ");
  scanf("%d", &principal);

  // Get the interest rate
  printf("Enter your interest rate (as a percentage, e.g. 5.5): ");
  scanf("%f", &interest);

  // Convert interest rate to a monthly rate
  interest = interest / 100 / 12;

  // Get the loan term in years
  printf("Enter your loan term in years: ");
  scanf("%d", &years);

  // Get the payment method
  printf("Choose your payment method:\n");
  printf("1. Monthly\n");
  printf("2. Bi-weekly\n");
  scanf("%d", &choice);

  // Calculate the monthly payment
  if (choice == 1) {
    payment = (principal * interest) / (1 - pow(1 + interest, -years * 12));
  } else if (choice == 2) {
    payment = (principal * interest) / (1 - pow(1 + interest, -years * 26));
  }

  // Calculate the total interest and total payment
  total_interest = (payment * years * 12) - principal;
  total_payment = payment * years * 12;

  // Print the results
  printf("-------------------------------------\n");
  printf("Monthly Payment: $%.2f\n", payment);
  printf("Total Interest: $%.2f\n", total_interest);
  printf("Total Payment: $%.2f\n", total_payment);
  printf("-------------------------------------\n");

  return 0;
}