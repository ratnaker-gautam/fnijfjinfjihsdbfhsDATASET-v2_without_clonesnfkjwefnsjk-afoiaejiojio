//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    double principal, rate, term, payment, total_interest, monthly_interest;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Please enter the interest rate (as a percentage): ");
    scanf("%lf", &rate);

    printf("Please enter the term of the mortgage (in years): ");
    scanf("%lf", &term);

    printf("Please enter the desired payment frequency:\n1. Monthly\n2. Bi-Weekly\n3. Weekly\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Please enter the monthly payment amount: ");
            scanf("%lf", &payment);
            monthly_interest = rate / 12;
            total_interest = principal * pow(1 + monthly_interest, term * 12) - principal;
            printf("Total Interest: $%.2lf\n", total_interest);
            printf("Monthly Payment: $%.2lf\n", payment);
            break;
        case 2:
            printf("Please enter the bi-weekly payment amount: ");
            scanf("%lf", &payment);
            monthly_interest = rate / 12;
            total_interest = principal * pow(1 + monthly_interest, term * 12) - principal;
            printf("Total Interest: $%.2lf\n", total_interest);
            printf("Bi-Weekly Payment: $%.2lf\n", payment);
            break;
        case 3:
            printf("Please enter the weekly payment amount: ");
            scanf("%lf", &payment);
            monthly_interest = rate / 12;
            total_interest = principal * pow(1 + monthly_interest, term * 12) - principal;
            printf("Total Interest: $%.2lf\n", total_interest);
            printf("Weekly Payment: $%.2lf\n", payment);
            break;
        default:
            printf("Invalid choice. Please choose 1, 2 or 3.\n");
            break;
    }

    return 0;
}