//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

int main() {
  double principal, interest, rate, payment, term;
  int choice;

  printf("Welcome to the Mortgage Calculator!\n");
  printf("Please enter the principal amount: ");
  scanf("%lf", &principal);

  do {
    printf("Please choose a calculation:\n");
    printf("1. Monthly Payment\n");
    printf("2. Total Interest\n");
    printf("3. Total Payments\n");
    printf("4. Amortization Schedule\n");
    scanf("%d", &choice);

    switch(choice) {
      case 1:
        printf("Please enter the interest rate (in percentage): ");
        scanf("%lf", &rate);
        printf("Please enter the loan term (in years): ");
        scanf("%lf", &term);
        payment = principal * rate / (1 - pow(1 + rate, -term * 12)) + principal * rate / (1 - pow(1 + rate, -term * 12 - 1));
        printf("Monthly payment: $%.2lf\n", payment);
        break;
      case 2:
        printf("Total interest: $%.2lf\n", principal * rate * term);
        break;
      case 3:
        printf("Total payments: $%.2lf\n", principal * (rate / 12) * term + principal * rate / (1 - pow(1 + rate, -term * 12)));
        break;
      case 4:
        printf("Amortization schedule:\n");
        printf("Month\tPayment\tPrincipal\tInterest\tBalance\n");
        for(int i=1; i<=term*12; i++) {
          double balance = principal * pow(1 + rate/12, i-1) - (i-1) * payment;
          double interest = payment - balance;
          printf("%d\t$%.2lf\t$%.2lf\t$%.2lf\t$%.2lf\n", i, payment, principal / (term*12), interest, balance);
        }
        break;
      default:
        printf("Invalid choice. Please try again.\n");
    }
  } while(1);

  return 0;
}