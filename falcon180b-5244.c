//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159

int main() {
    int choice;
    double principal, rate, term, payment;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please select an option:\n");
    printf("1. Calculate mortgage payment\n");
    printf("2. Calculate total interest paid\n");
    printf("3. Calculate total cost of mortgage\n");
    printf("4. Exit\n");

    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter the principal amount: $");
            scanf("%lf", &principal);

            printf("Enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);

            printf("Enter the term of the mortgage (in years): ");
            scanf("%lf", &term);

            payment = principal * rate / (1 - pow(1 + rate, -term));

            printf("Your monthly mortgage payment is: $%.2lf\n", payment);
            break;

        case 2:
            printf("Enter the principal amount: $");
            scanf("%lf", &principal);

            printf("Enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);

            printf("Enter the term of the mortgage (in years): ");
            scanf("%lf", &term);

            payment = principal * rate / (1 - pow(1 + rate, -term));

            double total_interest = (payment * term) - principal;

            printf("The total interest paid over the life of the mortgage is: $%.2lf\n", total_interest);
            break;

        case 3:
            printf("Enter the principal amount: $");
            scanf("%lf", &principal);

            printf("Enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);

            printf("Enter the term of the mortgage (in years): ");
            scanf("%lf", &term);

            payment = principal * rate / (1 - pow(1 + rate, -term));

            double total_cost = (payment * term) - principal;

            printf("The total cost of the mortgage is: $%.2lf\n", total_cost);
            break;

        case 4:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
    }

    return 0;
}