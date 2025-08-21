//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: irregular
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int main() {
    double principal, interest, rate, monthly_payment, total_payment, monthly_interest, total_interest;
    int num_years, num_months;
    char choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount (in dollars): ");
    scanf("%lf", &principal);

    printf("Please enter the interest rate (in percentage): ");
    scanf("%lf", &rate);

    printf("Please enter the number of years for the mortgage: ");
    scanf("%d", &num_years);

    printf("Please enter the number of months for the mortgage: ");
    scanf("%d", &num_months);

    monthly_payment = (principal * rate / 1200) * pow(1 + rate / 1200, num_years * 12);
    monthly_interest = rate / 1200;
    total_payment = principal * (rate / 1200) * (num_years * 12);
    total_interest = total_payment - principal;

    printf("\n");
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Payment: $%.2f\n", total_payment);
    printf("Total Interest: $%.2f\n", total_interest);

    printf("\n");
    printf("Would you like to see a breakdown of your payments? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        printf("\n");
        printf("Payment Breakdown:\n");
        printf("--------------------\n");
        printf("Year  Payment  Interest  Principal\n");
        printf("----  -------  --------  ---------\n");

        for (int i = 1; i <= num_years * 12; i++) {
            monthly_payment = (principal * rate / 1200) * pow(1 + rate / 1200, i);
            monthly_interest = rate / 1200;
            total_payment += monthly_payment;

            printf("%d  $%.2f  $%.2f  $%.2f\n", i, monthly_payment, monthly_interest, principal - monthly_interest);
        }
    }

    return 0;
}