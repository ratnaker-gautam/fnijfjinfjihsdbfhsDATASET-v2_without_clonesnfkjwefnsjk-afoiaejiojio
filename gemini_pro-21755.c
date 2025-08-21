//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
  double principal;
  double interest_rate;
  int term;
  char payment_frequency;  // 'm', 's', or 'a'
} Mortgage;

double calculate_monthly_payment(Mortgage m) {
  double r = m.interest_rate / 12;  // monthly interest rate
  int n = m.term * 12;            // total number of payments
  double payment = r * m.principal * pow((1 + r), n) / (pow((1 + r), n) - 1);
  return payment;
}

double calculate_semiannual_payment(Mortgage m) {
  double r = m.interest_rate / 2;  // semiannual interest rate
  int n = m.term * 2;            // total number of payments
  double payment = r * m.principal * pow((1 + r), n) / (pow((1 + r), n) - 1);
  return payment;
}

double calculate_annual_payment(Mortgage m) {
  double r = m.interest_rate;  // annual interest rate
  int n = m.term;            // total number of payments
  double payment = r * m.principal * pow((1 + r), n) / (pow((1 + r), n) - 1);
  return payment;
}

int main() {
  // Get the mortgage details from the user.
  Mortgage m;
  printf("Enter the principal amount: ");
  scanf("%lf", &m.principal);
  printf("Enter the interest rate (as a percentage): ");
  scanf("%lf", &m.interest_rate);
  printf("Enter the loan term (in years): ");
  scanf("%d", &m.term);
  printf("Enter the payment frequency ('m' for monthly, 's' for semiannually, or 'a' for annually): ");
  scanf(" %c", &m.payment_frequency);

  // Calculate the monthly payment.
  double payment;
  switch (m.payment_frequency) {
    case 'm':
      payment = calculate_monthly_payment(m);
      break;
    case 's':
      payment = calculate_semiannual_payment(m);
      break;
    case 'a':
      payment = calculate_annual_payment(m);
      break;
    default:
      printf("Invalid payment frequency.\n");
      return 1;
  }

  // Print the payment amount.
  printf("The monthly payment is: %.2f\n", payment);

  return 0;
}