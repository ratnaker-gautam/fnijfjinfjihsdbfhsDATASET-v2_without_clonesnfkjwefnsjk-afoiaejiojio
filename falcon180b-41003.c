//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX 1000000
#define MIN 1000

int main() {
    int choice;
    double principal, rate, term, payment, total_interest, monthly_interest;

    printf("Welcome to the Happy Mortgage Calculator!\n");
    printf("Which calculation would you like to perform?\n");
    printf("1. Calculate monthly payment\n");
    printf("2. Calculate total interest paid over the life of the loan\n");
    printf("3. Calculate the total cost of the loan (principal + interest)\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);
            printf("Enter the term of the loan in months: ");
            scanf("%d", &term);

            payment = principal * rate / (1 - pow(1 + rate, -term));

            printf("Your monthly payment is: $%.2lf\n", payment);
            break;

        case 2:
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);
            printf("Enter the term of the loan in months: ");
            scanf("%d", &term);

            total_interest = principal * rate * term;

            printf("The total interest paid over the life of the loan is: $%.2lf\n", total_interest);
            break;

        case 3:
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);
            printf("Enter the term of the loan in months: ");
            scanf("%d", &term);

            payment = principal * rate / (1 - pow(1 + rate, -term));
            total_interest = principal * rate * term;
            printf("The total cost of the loan (principal + interest) is: $%.2lf\n", principal + total_interest);
            break;

        default:
            printf("Invalid choice. Exiting program.\n");
            exit(0);
    }

    return 0;
}