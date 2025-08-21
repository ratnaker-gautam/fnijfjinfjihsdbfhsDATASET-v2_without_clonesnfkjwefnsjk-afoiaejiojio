//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
  double principal;
  double interest_rate;
  int term_years;
  int term_months;
} mortgage_details;

typedef struct {
  double monthly_payment;
  double total_interest;
  double total_cost;
} mortgage_results;

mortgage_details get_mortgage_details() {
  mortgage_details details;

  printf("Enter the principal amount: ");
  scanf("%lf", &details.principal);

  printf("Enter the interest rate (as a percentage): ");
  scanf("%lf", &details.interest_rate);

  printf("Enter the loan term in years: ");
  scanf("%d", &details.term_years);

  printf("Enter the loan term in months: ");
  scanf("%d", &details.term_months);

  return details;
}

mortgage_results calculate_mortgage_results(mortgage_details details) {
  mortgage_results results;

  double monthly_interest_rate = details.interest_rate / 100 / 12;
  int term_months = details.term_years * 12 + details.term_months;
  double numerator = monthly_interest_rate * pow((1 + monthly_interest_rate), term_months);
  double denominator = pow((1 + monthly_interest_rate), term_months) - 1;
  results.monthly_payment = details.principal * (numerator / denominator);

  results.total_interest = results.monthly_payment * term_months - details.principal;
  results.total_cost = results.monthly_payment * term_months;

  return results;
}

void print_mortgage_results(mortgage_details details, mortgage_results results) {
  printf("Mortgage Details:\n");
  printf("  - Principal: $%.2f\n", details.principal);
  printf("  - Interest Rate: %.2f%%\n", details.interest_rate);
  printf("  - Term: %d years %d months\n", details.term_years, details.term_months);

  printf("\nMortgage Results:\n");
  printf("  - Monthly Payment: $%.2f\n", results.monthly_payment);
  printf("  - Total Interest: $%.2f\n", results.total_interest);
  printf("  - Total Cost: $%.2f\n", results.total_cost);
}

int main() {
  mortgage_details details = get_mortgage_details();
  mortgage_results results = calculate_mortgage_results(details);
  print_mortgage_results(details, results);
  return 0;
}