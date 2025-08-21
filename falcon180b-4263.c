//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate mortgage payment
double mortgage_payment(double principal, double interest_rate, int years, int months) {
  double monthly_interest_rate = interest_rate / 1200;
  double payment = (principal * monthly_interest_rate * pow(1 + monthly_interest_rate, years * 12 + months)) / (pow(1 + monthly_interest_rate, years * 12) - 1);
  return payment;
}

// Function to calculate total interest paid
double total_interest_paid(double principal, double interest_rate, int years, int months) {
  double monthly_interest_rate = interest_rate / 1200;
  double payment = mortgage_payment(principal, interest_rate, years, months);
  double total_payments = years * 12 + months;
  double total_interest = (total_payments * payment) - principal;
  return total_interest;
}

// Function to calculate amortization schedule
void amortization_schedule(double principal, double interest_rate, int years, int months) {
  double monthly_interest_rate = interest_rate / 1200;
  double payment = mortgage_payment(principal, interest_rate, years, months);
  double total_payments = years * 12 + months;
  double total_interest = total_interest_paid(principal, interest_rate, years, months);
  double balance = principal;
  
  printf("Amortization Schedule\n");
  printf("---------------------\n");
  printf("Principal: $%.2f\n", principal);
  printf("Interest Rate: %.2f%%\n", interest_rate * 100);
  printf("Years: %d\n", years);
  printf("Months: %d\n", months);
  printf("Monthly Payment: $%.2f\n", payment);
  printf("Total Payments: %d\n", total_payments);
  printf("Total Interest: $%.2f\n", total_interest);
  printf("---------------------------------\n");
  
  printf("Month\tPayment\tPrincipal\tInterest\tBalance\n");
  printf("---------------------------------\n");
  
  for (int i = 1; i <= total_payments; i++) {
    double current_balance = balance;
    double current_payment = payment;
    double current_interest = current_payment - (current_balance / (total_payments - i + 1));
    double current_principal = current_payment - current_interest;
    balance -= current_principal;
    
    printf("%d\t$%.2f\t$%.2f\t$%.2f\t$%.2f\n", i, current_payment, current_principal, current_interest, balance);
  }
}

int main() {
  double principal, interest_rate;
  int years, months;
  
  printf("Enter principal: ");
  scanf("%lf", &principal);
  
  printf("Enter interest rate: ");
  scanf("%lf", &interest_rate);
  
  printf("Enter years: ");
  scanf("%d", &years);
  
  printf("Enter months: ");
  scanf("%d", &months);
  
  double payment = mortgage_payment(principal, interest_rate, years, months);
  double total_interest = total_interest_paid(principal, interest_rate, years, months);
  
  printf("Monthly Payment: $%.2f\n", payment);
  printf("Total Interest Paid: $%.2f\n", total_interest);
  
  amortization_schedule(principal, interest_rate, years, months);
  
  return 0;
}