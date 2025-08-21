//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Dennis Ritchie
#include <stdio.h>
#include <math.h>

#define PI 3.14159

int main() {

    double principal, rate, term, payment;
    int choice;

    printf("Welcome to the Mortgage Calculator\n");
    printf("Please select an option:\n");
    printf("1. Calculate monthly payment\n");
    printf("2. Calculate total interest paid\n");
    printf("3. Calculate total cost of mortgage\n");
    printf("4. Exit\n");

    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate: ");
            scanf("%lf", &rate);
            printf("Enter the term in years: ");
            scanf("%lf", &term);

            payment = principal * rate * pow((1 + rate), term) / (rate * (1 - pow(1 + rate, -term)));

            printf("Monthly payment: $%.2lf\n", payment);
            break;

        case 2:
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate: ");
            scanf("%lf", &rate);
            printf("Enter the term in years: ");
            scanf("%lf", &term);

            payment = principal * rate * pow((1 + rate), term) / (rate * (1 - pow(1 + rate, -term)));

            double interest = payment * term - principal;

            printf("Total interest paid: $%.2lf\n", interest);
            break;

        case 3:
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate: ");
            scanf("%lf", &rate);
            printf("Enter the term in years: ");
            scanf("%lf", &term);

            payment = principal * rate * pow((1 + rate), term) / (rate * (1 - pow(1 + rate, -term)));

            double totalCost = payment * term;

            printf("Total cost of mortgage: $%.2lf\n", totalCost);
            break;

        case 4:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
    }

    return 0;
}