//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    int choice;
    double principal, rate, time;
    double emi, total_interest, total_amount;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please select an option:\n");
    printf("1. Calculate EMI\n");
    printf("2. Calculate total interest\n");
    printf("3. Calculate total amount\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter time period in years: ");
            scanf("%lf", &time);

            emi = principal * rate * pow(1 + rate, time) / (pow(1 + rate, time) - 1);

            printf("EMI: $%.2lf\n", emi);
            break;

        case 2:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter time period in years: ");
            scanf("%lf", &time);

            total_interest = principal * rate * time;

            printf("Total interest: $%.2lf\n", total_interest);
            break;

        case 3:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter time period in years: ");
            scanf("%lf", &time);

            total_amount = principal * pow(1 + rate, time);

            printf("Total amount: $%.2lf\n", total_amount);
            break;

        default:
            printf("Invalid choice.\n");
    }

    return 0;
}