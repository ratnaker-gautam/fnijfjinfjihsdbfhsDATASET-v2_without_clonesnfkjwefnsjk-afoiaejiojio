//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: automated
#include <stdio.h>
#include <math.h>

#define PI 3.14159

int main() {
    double principal, rate, term, payment, total_interest;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please select an option:\n");
    printf("1. Calculate monthly payment\n");
    printf("2. Calculate total interest\n");
    printf("3. Exit\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate (%): ");
            scanf("%lf", &rate);
            printf("Enter term in years: ");
            scanf("%d", &term);

            payment = (principal * rate / (1 - pow(1 + rate, -term))) / 12;
            printf("Monthly payment: $%.2lf\n", payment);
            break;

        case 2:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate (%): ");
            scanf("%lf", &rate);
            printf("Enter term in years: ");
            scanf("%d", &term);

            total_interest = principal * rate * term;
            printf("Total interest: $%.2lf\n", total_interest);
            break;

        case 3:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}