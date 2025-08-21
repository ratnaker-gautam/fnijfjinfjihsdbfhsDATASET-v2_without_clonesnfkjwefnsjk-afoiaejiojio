//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of payments allowed
#define MAX_PAYMENTS 360

// Define the maximum loan amount allowed
#define MAX_LOAN_AMOUNT 1000000

// Define the minimum down payment allowed
#define MIN_DOWN_PAYMENT 0.05

int main() {
  double loan_amount, down_payment, interest_rate, monthly_payment, total_cost;
  int num_payments;
  
  // Get the loan amount from the user
  printf("Enter the loan amount: ");
  scanf("%lf", &loan_amount);
  
  // Ensure the loan amount is within the allowed range
  if (loan_amount > MAX_LOAN_AMOUNT) {
    printf("Error: Loan amount must be less than or equal to $1,000,000.\n");
    exit(1);
  }
  
  // Get the down payment from the user
  printf("Enter the down payment (as a percentage of the loan amount): ");
  scanf("%lf", &down_payment);
  
  // Ensure the down payment is within the allowed range
  if (down_payment < MIN_DOWN_PAYMENT) {
    printf("Error: Down payment must be at least 5% of the loan amount.\n");
    exit(1);
  }
  
  // Get the interest rate from the user
  printf("Enter the interest rate (as a percentage): ");
  scanf("%lf", &interest_rate);
  
  // Ensure the interest rate is within the allowed range
  if (interest_rate < 0 || interest_rate > 100) {
    printf("Error: Interest rate must be between 0% and 100%.\n");
    exit(1);
  }
  
  // Calculate the monthly payment
  monthly_payment = (loan_amount * interest_rate) / (1 - pow(1 + interest_rate, -num_payments));
  
  // Calculate the total cost of the loan
  total_cost = monthly_payment * num_payments;
  
  // Print the results
  printf("Loan amount: $%.2f\n", loan_amount);
  printf("Down payment: $%.2f\n", down_payment * loan_amount);
  printf("Interest rate: %.2f%%\n", interest_rate);
  printf("Monthly payment: $%.2f\n", monthly_payment);
  printf("Total cost of the loan: $%.2f\n", total_cost);
  
  return 0;
}