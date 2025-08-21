//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    char choice;
    double principal, rate, term;
    double payment, total_interest, monthly_interest;
    int num_payments;

    printf("Welcome to the Happy Mortgage Calculator!\n\n");
    printf("Please enter your choices:\n");
    printf("A) Calculate monthly payment\n");
    printf("B) Calculate total interest paid\n");
    printf("C) Calculate number of payments\n");
    scanf("%c", &choice);

    switch(choice) {
        case 'A':
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);
            printf("Enter the term of the mortgage in years: ");
            scanf("%lf", &term);

            num_payments = term * 12;
            payment = (principal * rate) / (1 - pow(1 + rate, -num_payments));

            printf("\nYour monthly payment is: $%.2f\n", payment);
            break;

        case 'B':
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);
            printf("Enter the term of the mortgage in years: ");
            scanf("%lf", &term);

            num_payments = term * 12;
            total_interest = principal * rate * num_payments;

            printf("\nThe total interest paid is: $%.2f\n", total_interest);
            break;

        case 'C':
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);
            printf("Enter the term of the mortgage in years: ");
            scanf("%lf", &term);

            num_payments = term * 12;

            printf("\nThe number of payments is: %d\n", num_payments);
            break;

        default:
            printf("Invalid choice. Please try again.\n");
    }

    return 0;
}