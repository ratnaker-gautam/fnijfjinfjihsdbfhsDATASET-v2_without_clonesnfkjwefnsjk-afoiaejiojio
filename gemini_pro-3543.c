//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// This program calculates the monthly payment of a mortgage
// in a very funny way.

// Define some funny constants
#define MORTGAGE_RATE 0.069 // Nice
#define LOAN_TERM 30 // Thirty, flirty, and thriving
#define LOAN_AMOUNT 200000 // Two hundred thousand dollars, no biggie

// The main function
int main() {
  // Print a funny header
  printf("Welcome to the Mortgage Calculator Extravaganza!\n");
  printf("Get ready for some mathematical hijinks!\n");

  // Get the loan amount from the user
  printf("How much do you want to borrow, my friend? (Enter a number between 1 and 1,000,000): ");
  int loan_amount;
  scanf("%d", &loan_amount);

  // Check if the loan amount is valid
  if (loan_amount < 1 || loan_amount > 1000000) {
    printf("Come on, man. Be realistic. Try again.\n");
    return 1;
  }

  // Get the loan term from the user
  printf("How many years do you want to spread this debt over? (Enter a number between 15 and 50): ");
  int loan_term;
  scanf("%d", &loan_term);

  // Check if the loan term is valid
  if (loan_term < 15 || loan_term > 50) {
    printf("Dude, you're either gonna be in debt forever or pay it off in a flash. Try again.\n");
    return 1;
  }

  // Get the mortgage rate from the user
  printf("What's the interest rate on this bad boy? (Enter a number between 1 and 10): ");
  float mortgage_rate;
  scanf("%f", &mortgage_rate);

  // Convert the mortgage rate to a monthly rate
  float monthly_rate = mortgage_rate / 12;

  // Calculate the monthly payment
  float monthly_payment = (loan_amount * monthly_rate) / (1 - pow(1 + monthly_rate, -loan_term * 12));

  // Print the monthly payment
  printf("Congratulations! Your monthly payment is... drumroll please...\n");
  printf("$%.2f\n", monthly_payment);

  // Print a funny footer
  printf("Now go forth and conquer your mortgage, my friend!\n");
  printf("May your payments be low and your equity be high.\n");

  return 0;
}