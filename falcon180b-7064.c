//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double principal, interest, time, payment, rate, totalInterest, monthlyInterest;
    int choice;

    printf("Welcome to the Mind-Bending Mortgage Calculator!\n");
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);
    printf("Please enter the interest rate (%): ");
    scanf("%lf", &rate);
    printf("Please enter the time period (years): ");
    scanf("%lf", &time);

    if (rate > 100) {
        printf("Invalid input! Interest rate cannot be greater than 100%.\n");
        exit(1);
    }

    payment = principal * rate / (1 - pow(1 + rate, -time * 12));
    totalInterest = payment * time * 12 - principal;
    monthlyInterest = totalInterest / time * 12;

    printf("\nYour monthly payment will be: $%.2lf\n", payment);
    printf("Total interest paid over the life of the loan: $%.2lf\n", totalInterest);
    printf("Monthly interest paid: $%.2lf\n", monthlyInterest);

    printf("\nWould you like to see an amortization schedule? (y/n) ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        int month;
        double balance = principal, interestPaid = 0, principalPaid = 0;

        printf("\nAmortization Schedule:\n");
        printf("Month\tPayment\tInterest\tPrincipal\tBalance\n");

        for (month = 1; month <= time * 12; month++) {
            interestPaid += payment - principal;
            principalPaid += principal;
            balance -= principal;

            printf("%d\t%.2lf\t%.2lf\t%.2lf\t%.2lf\n", month, payment, interestPaid, principalPaid, balance);
        }
    }

    return 0;
}