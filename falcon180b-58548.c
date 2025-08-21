//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double principal, interest, term, payment, total_interest, monthly_interest;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);
    printf("Please enter the interest rate: ");
    scanf("%lf", &interest);
    printf("Please enter the term in years: ");
    scanf("%lf", &term);

    payment = principal * interest / (1 - pow(1 + interest, -term));
    total_interest = payment * term - principal;

    printf("\nYour monthly payment will be: $%.2lf\n", payment);
    printf("You will pay a total of $%.2lf in interest over the life of the loan.\n", total_interest);

    while (1) {
        printf("\nWould you like to:\n");
        printf("1. Calculate a new mortgage\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("\nPlease enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Please enter the interest rate: ");
            scanf("%lf", &interest);
            printf("Please enter the term in years: ");
            scanf("%lf", &term);

            payment = principal * interest / (1 - pow(1 + interest, -term));
            total_interest = payment * term - principal;

            printf("\nYour monthly payment will be: $%.2lf\n", payment);
            printf("You will pay a total of $%.2lf in interest over the life of the loan.\n", total_interest);
        } else if (choice == 2) {
            printf("\nThank you for using the Mortgage Calculator. Goodbye!\n");
            break;
        } else {
            printf("\nInvalid choice. Please try again.\n");
        }
    }

    return 0;
}