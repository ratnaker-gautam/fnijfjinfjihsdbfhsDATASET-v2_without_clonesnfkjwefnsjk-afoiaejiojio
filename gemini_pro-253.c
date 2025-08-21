//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: sophisticated
#include <stdio.h>
#include <math.h>

// Define the constants
#define MONTHS_IN_YEAR 12

// Define the function to calculate the monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int years) {
  // Convert the interest rate to a monthly rate
  double monthly_interest_rate = interest_rate / MONTHS_IN_YEAR;

  // Calculate the number of months in the loan
  int months = years * MONTHS_IN_YEAR;

  // Calculate the monthly payment
  double monthly_payment = principal * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -months));

  // Return the monthly payment
  return monthly_payment;
}

// Define the function to print the amortization table
void print_amortization_table(double principal, double interest_rate, int years) {
  // Calculate the monthly payment
  double monthly_payment = calculate_monthly_payment(principal, interest_rate, years);

  // Print the header of the amortization table
  printf("Month\tPrincipal\tInterest\tPayment\tBalance\n");

  // Calculate and print the amortization table
  double balance = principal;
  for (int month = 1; month <= years * MONTHS_IN_YEAR; month++) {
    // Calculate the interest paid in the month
    double interest_paid = balance * interest_rate / MONTHS_IN_YEAR;

    // Calculate the principal paid in the month
    double principal_paid = monthly_payment - interest_paid;

    // Calculate the new balance
    balance -= principal_paid;

    // Print the row of the amortization table
    printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", month, balance, interest_paid, monthly_payment, balance);
  }
}

// Define the main function
int main() {
  // Get the input from the user
  double principal;
  printf("Enter the principal amount: ");
  scanf("%lf", &principal);

  double interest_rate;
  printf("Enter the interest rate (as a percentage): ");
  scanf("%lf", &interest_rate);

  int years;
  printf("Enter the number of years: ");
  scanf("%d", &years);

  // Calculate the monthly payment
  double monthly_payment = calculate_monthly_payment(principal, interest_rate, years);

  // Print the monthly payment
  printf("The monthly payment is: %.2f\n", monthly_payment);

  // Print the amortization table
  print_amortization_table(principal, interest_rate, years);

  // Return 0 to indicate success
  return 0;
}