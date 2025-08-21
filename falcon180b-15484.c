//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: realistic
#include <stdio.h>
#include <math.h>

int main() {
    double principal, rate, term, payment, total_interest;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");

    printf("Please enter the principal amount: $");
    scanf("%lf", &principal);

    printf("Please enter the interest rate (as a percentage): ");
    scanf("%lf", &rate);

    printf("Please enter the term of the mortgage (in years): ");
    scanf("%d", &term);

    printf("Please choose a payment schedule:\n");
    printf("1. Monthly\n");
    printf("2. Bi-weekly\n");
    printf("3. Weekly\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            // Monthly payment calculation
            payment = (principal * rate / 12) / (1 - pow(1 + rate / 12, -term * 12));
            total_interest = payment * term * 12 - principal;
            printf("Your monthly payment is: $%.2lf\n", payment);
            printf("Total interest paid over the term of the mortgage: $%.2lf\n", total_interest);
            break;
        case 2:
            // Bi-weekly payment calculation
            payment = (principal * rate / 26) / (1 - pow(1 + rate / 26, -term * 26));
            total_interest = payment * term * 26 - principal;
            printf("Your bi-weekly payment is: $%.2lf\n", payment);
            printf("Total interest paid over the term of the mortgage: $%.2lf\n", total_interest);
            break;
        case 3:
            // Weekly payment calculation
            payment = (principal * rate / 52) / (1 - pow(1 + rate / 52, -term * 52));
            total_interest = payment * term * 52 - principal;
            printf("Your weekly payment is: $%.2lf\n", payment);
            printf("Total interest paid over the term of the mortgage: $%.2lf\n", total_interest);
            break;
        default:
            printf("Invalid choice. Please choose a valid payment schedule.\n");
    }

    return 0;
}