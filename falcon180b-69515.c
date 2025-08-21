//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    float principal, interest_rate, monthly_payment, num_of_months;
    int choice;
    float total_interest, total_payment;

    printf("Welcome to the Romantic Mortgage Calculator!\n");
    printf("This program will help you calculate your monthly mortgage payments based on the principal amount, interest rate, and number of months.\n");
    printf("Please enter your choices:\n");
    printf("1. Calculate monthly payment\n");
    printf("2. Calculate total interest\n");
    printf("3. Calculate total payment\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Please enter the principal amount: ");
            scanf("%f", &principal);
            printf("Please enter the interest rate: ");
            scanf("%f", &interest_rate);
            printf("Please enter the number of months: ");
            scanf("%f", &num_of_months);

            monthly_payment = (principal * interest_rate) / (1 - pow(1 + interest_rate, -num_of_months));

            printf("Your monthly mortgage payment is: $%.2f\n", monthly_payment);
            break;

        case 2:
            printf("Please enter the principal amount: ");
            scanf("%f", &principal);
            printf("Please enter the interest rate: ");
            scanf("%f", &interest_rate);
            printf("Please enter the number of months: ");
            scanf("%f", &num_of_months);

            total_interest = (principal * interest_rate * num_of_months) / (1 - pow(1 + interest_rate, -num_of_months)) - principal;

            printf("The total interest paid over the life of the loan is: $%.2f\n", total_interest);
            break;

        case 3:
            printf("Please enter the principal amount: ");
            scanf("%f", &principal);
            printf("Please enter the interest rate: ");
            scanf("%f", &interest_rate);
            printf("Please enter the number of months: ");
            scanf("%f", &num_of_months);

            total_payment = monthly_payment * num_of_months;

            printf("The total payment over the life of the loan is: $%.2f\n", total_payment);
            break;

        default:
            printf("Invalid choice. Please try again.\n");
    }

    return 0;
}