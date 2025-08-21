//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the monthly payment
double calculate_monthly_payment(double loan_amount, double interest_rate, int loan_term) {
  // Convert the interest rate to a decimal
  double decimal_interest_rate = interest_rate / 100 / 12;

  // Calculate the monthly payment
  double monthly_payment = (loan_amount * decimal_interest_rate) / (1 - pow(1 + decimal_interest_rate, -loan_term));

  return monthly_payment;
}

// Function to print the amortization schedule
void print_amortization_schedule(double loan_amount, double interest_rate, int loan_term) {
  // Calculate the monthly payment
  double monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, loan_term);

  // Create a table to store the amortization schedule
  double amortization_schedule[loan_term][4];

  // Calculate the values for each row of the table
  for (int i = 0; i < loan_term; i++) {
    // Calculate the beginning balance
    amortization_schedule[i][0] = loan_amount;

    // Calculate the interest payment
    amortization_schedule[i][1] = loan_amount * (interest_rate / 100 / 12);

    // Calculate the principal payment
    amortization_schedule[i][2] = monthly_payment - amortization_schedule[i][1];

    // Calculate the ending balance
    amortization_schedule[i][3] = loan_amount - amortization_schedule[i][2];

    // Update the loan amount for the next row
    loan_amount = amortization_schedule[i][3];
  }

  // Print the table
  printf("Amortization Schedule\n");
  printf("---------------------------------------------------------------------\n");
  printf("| Month | Beginning Balance | Interest Payment | Principal Payment | Ending Balance |\n");
  printf("---------------------------------------------------------------------\n");
  for (int i = 0; i < loan_term; i++) {
    printf("| %3d | %15.2f | %15.2f | %15.2f | %15.2f |\n", i + 1, amortization_schedule[i][0], amortization_schedule[i][1], amortization_schedule[i][2], amortization_schedule[i][3]);
  }
  printf("---------------------------------------------------------------------\n");
}

// Function to get user input
void get_user_input(double *loan_amount, double *interest_rate, int *loan_term) {
  // Get the loan amount
  printf("Enter the loan amount: ");
  scanf("%lf", loan_amount);

  // Get the interest rate
  printf("Enter the interest rate (%%): ");
  scanf("%lf", interest_rate);

  // Get the loan term
  printf("Enter the loan term (years): ");
  scanf("%d", loan_term);
}

// Main function
int main() {
  // Get user input
  double loan_amount, interest_rate;
  int loan_term;
  get_user_input(&loan_amount, &interest_rate, &loan_term);

  // Calculate the monthly payment
  double monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, loan_term);

  // Print the monthly payment
  printf("The monthly payment is: $%.2f\n", monthly_payment);

  // Print the amortization schedule
  print_amortization_schedule(loan_amount, interest_rate, loan_term);

  return 0;
}