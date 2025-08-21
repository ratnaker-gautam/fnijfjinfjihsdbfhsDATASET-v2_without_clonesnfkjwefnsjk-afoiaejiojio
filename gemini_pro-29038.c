//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of characters in a string
#define MAX_STRING_LENGTH 255

// Define the number of months in a year
#define MONTHS_IN_YEAR 12

// Define the number of years in a decade
#define YEARS_IN_DECADE 10

// Define the minimum and maximum values for the interest rate
#define MIN_INTEREST_RATE 0.01
#define MAX_INTEREST_RATE 0.20

// Define the minimum and maximum values for the loan amount
#define MIN_LOAN_AMOUNT 10000
#define MAX_LOAN_AMOUNT 1000000

// Define the minimum and maximum values for the loan term
#define MIN_LOAN_TERM 1
#define MAX_LOAN_TERM 30

// Define the format string for the currency
#define CURRENCY_FORMAT "$%.2f"

// Define the format string for the percentage
#define PERCENTAGE_FORMAT "%.2f%%"

// Define the format string for the number of months
#define MONTHS_FORMAT "%d months"

// Define the format string for the number of years
#define YEARS_FORMAT "%d years"

// Define the format string for the number of decades
#define DECADES_FORMAT "%d decades"

// Define the format string for the monthly payment
#define MONTHLY_PAYMENT_FORMAT "%.2f"

// Define the format string for the total interest paid
#define TOTAL_INTEREST_PAID_FORMAT "%.2f"

// Define the format string for the total cost of the loan
#define TOTAL_COST_OF_LOAN_FORMAT "%.2f"

// Define the structure for the loan parameters
typedef struct {
  double interest_rate;
  double loan_amount;
  int loan_term;
} loan_parameters;

// Function to get the loan parameters from the user
loan_parameters get_loan_parameters(void) {
  loan_parameters parameters;

  // Get the interest rate from the user
  printf("Enter the interest rate (as a percentage): ");
  scanf("%lf", &parameters.interest_rate);

  // Validate the interest rate
  if (parameters.interest_rate < MIN_INTEREST_RATE || parameters.interest_rate > MAX_INTEREST_RATE) {
    printf("Error: The interest rate must be between %.2f%% and %.2f%%.\n", MIN_INTEREST_RATE * 100, MAX_INTEREST_RATE * 100);
    exit(EXIT_FAILURE);
  }

  // Get the loan amount from the user
  printf("Enter the loan amount: ");
  scanf("%lf", &parameters.loan_amount);

  // Validate the loan amount
  if (parameters.loan_amount < MIN_LOAN_AMOUNT || parameters.loan_amount > MAX_LOAN_AMOUNT) {
    printf("Error: The loan amount must be between %s and %s.\n", CURRENCY_FORMAT, MIN_LOAN_AMOUNT, CURRENCY_FORMAT, MAX_LOAN_AMOUNT);
    exit(EXIT_FAILURE);
  }

  // Get the loan term from the user
  printf("Enter the loan term (in years): ");
  scanf("%d", &parameters.loan_term);

  // Validate the loan term
  if (parameters.loan_term < MIN_LOAN_TERM || parameters.loan_term > MAX_LOAN_TERM) {
    printf("Error: The loan term must be between %d and %d years.\n", MIN_LOAN_TERM, MAX_LOAN_TERM);
    exit(EXIT_FAILURE);
  }

  // Return the loan parameters
  return parameters;
}

// Function to calculate the monthly payment for a loan
double calculate_monthly_payment(loan_parameters parameters) {
  // Calculate the monthly interest rate
  double monthly_interest_rate = parameters.interest_rate / MONTHS_IN_YEAR;

  // Calculate the number of payments
  int number_of_payments = parameters.loan_term * MONTHS_IN_YEAR;

  // Calculate the monthly payment
  double monthly_payment = parameters.loan_amount * monthly_interest_rate * pow(1 + monthly_interest_rate, number_of_payments) / (pow(1 + monthly_interest_rate, number_of_payments) - 1);

  // Return the monthly payment
  return monthly_payment;
}

// Function to calculate the total interest paid over the life of a loan
double calculate_total_interest_paid(loan_parameters parameters, double monthly_payment) {
  // Calculate the number of payments
  int number_of_payments = parameters.loan_term * MONTHS_IN_YEAR;

  // Calculate the total interest paid
  double total_interest_paid = monthly_payment * number_of_payments - parameters.loan_amount;

  // Return the total interest paid
  return total_interest_paid;
}

// Function to calculate the total cost of a loan
double calculate_total_cost_of_loan(loan_parameters parameters, double monthly_payment) {
  // Calculate the total interest paid
  double total_interest_paid = calculate_total_interest_paid(parameters, monthly_payment);

  // Calculate the total cost of the loan
  double total_cost_of_loan = parameters.loan_amount + total_interest_paid;

  // Return the total cost of the loan
  return total_cost_of_loan;
}

// Function to print the loan summary
void print_loan_summary(loan_parameters parameters, double monthly_payment, double total_interest_paid, double total_cost_of_loan) {
  // Print the loan parameters
  printf("Loan Parameters:\n");
  printf("  Interest Rate: " PERCENTAGE_FORMAT "\n", parameters.interest_rate * 100);
  printf("  Loan Amount: " CURRENCY_FORMAT "\n", parameters.loan_amount);
  printf("  Loan Term: " YEARS_FORMAT "\n", parameters.loan_term);

  // Print the monthly payment
  printf("\nMonthly Payment: " MONTHLY_PAYMENT_FORMAT "\n", monthly_payment);

  // Print the total interest paid
  printf("\nTotal Interest Paid: " TOTAL_INTEREST_PAID_FORMAT "\n", total_interest_paid);

  // Print the total cost of the loan
  printf("\nTotal Cost of Loan: " TOTAL_COST_OF_LOAN_FORMAT "\n", total_cost_of_loan);
}

// Main function
int main(void) {
  // Get the loan parameters from the user
  loan_parameters parameters = get_loan_parameters();

  // Calculate the monthly payment
  double monthly_payment = calculate_monthly_payment(parameters);

  // Calculate the total interest paid
  double total_interest_paid = calculate_total_interest_paid(parameters, monthly_payment);

  // Calculate the total cost of the loan
  double total_cost_of_loan = calculate_total_cost_of_loan(parameters, monthly_payment);

  // Print the loan summary
  print_loan_summary(parameters, monthly_payment, total_interest_paid, total_cost_of_loan);

  return EXIT_SUCCESS;
}