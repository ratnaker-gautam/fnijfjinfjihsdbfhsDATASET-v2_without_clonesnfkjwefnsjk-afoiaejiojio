//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    char choice;
    double loan_amount, interest_rate, term, monthly_payment, total_interest, total_payment;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please select an option:\n");
    printf("A - Calculate monthly payment\n");
    printf("B - Calculate total interest paid\n");
    printf("C - Calculate total payment\n");
    scanf("%c", &choice);

    switch(choice) {
        case 'A':
            printf("Enter loan amount: ");
            scanf("%lf", &loan_amount);
            printf("Enter interest rate (as a decimal): ");
            scanf("%lf", &interest_rate);
            printf("Enter term in years: ");
            scanf("%lf", &term);

            monthly_payment = loan_amount * (interest_rate / (12 * 100)) * pow((1 + (interest_rate / 12)), term * 12) / (pow((1 + (interest_rate / 12)), term * 12) - 1);

            printf("Monthly payment: $%.2f\n", monthly_payment);
            break;

        case 'B':
            printf("Enter loan amount: ");
            scanf("%lf", &loan_amount);
            printf("Enter interest rate (as a decimal): ");
            scanf("%lf", &interest_rate);
            printf("Enter term in years: ");
            scanf("%lf", &term);

            total_interest = loan_amount * (interest_rate / (12 * 100)) * pow((1 + (interest_rate / 12)), term * 12) - loan_amount;

            printf("Total interest paid: $%.2f\n", total_interest);
            break;

        case 'C':
            printf("Enter loan amount: ");
            scanf("%lf", &loan_amount);
            printf("Enter interest rate (as a decimal): ");
            scanf("%lf", &interest_rate);
            printf("Enter term in years: ");
            scanf("%lf", &term);

            total_payment = loan_amount * (interest_rate / (12 * 100)) * pow((1 + (interest_rate / 12)), term * 12);

            printf("Total payment: $%.2f\n", total_payment);
            break;

        default:
            printf("Invalid input. Please try again.\n");
            break;
    }

    return 0;
}