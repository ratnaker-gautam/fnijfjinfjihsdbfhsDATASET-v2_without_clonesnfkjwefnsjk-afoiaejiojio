//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    int choice;
    double principal, rate, term, payment;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please select an option:\n");
    printf("1. Calculate monthly payment\n");
    printf("2. Calculate total interest\n");
    printf("3. Calculate total cost of mortgage\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter principal amount: $");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter term in years: ");
            scanf("%lf", &term);

            payment = (principal * rate * pow(1 + rate, term)) / (1 - pow(1 + rate, -term));

            printf("Your monthly payment is: $%.2f\n", payment);
            break;

        case 2:
            printf("Enter principal amount: $");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter term in years: ");
            scanf("%lf", &term);

            payment = (principal * rate * pow(1 + rate, term)) / (1 - pow(1 + rate, -term));

            printf("Total interest paid: $%.2f\n", (payment * term) - principal);
            break;

        case 3:
            printf("Enter principal amount: $");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter term in years: ");
            scanf("%lf", &term);

            payment = (principal * rate * pow(1 + rate, term)) / (1 - pow(1 + rate, -term));

            printf("Total cost of mortgage: $%.2f\n", (payment * term) - principal);
            break;

        default:
            printf("Invalid choice. Please try again.\n");
    }

    return 0;
}