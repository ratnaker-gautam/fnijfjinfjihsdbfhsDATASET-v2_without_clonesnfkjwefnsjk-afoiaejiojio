//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: minimalist
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double principal, rate, term, payment;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Please choose a payment type:\n");
    printf("1. Monthly payment\n");
    printf("2. Bi-weekly payment\n");
    printf("3. Weekly payment\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Please enter the interest rate: ");
            scanf("%lf", &rate);
            printf("Please enter the term in years: ");
            scanf("%d", &term);
            payment = principal * rate / (1 - pow(1 + rate, -term * 12));
            printf("Your monthly payment is $%.2lf.\n", payment);
            break;
        case 2:
            printf("Please enter the interest rate: ");
            scanf("%lf", &rate);
            printf("Please enter the term in years: ");
            scanf("%d", &term);
            payment = principal * rate / (1 - pow(1 + rate, -term * 26));
            printf("Your bi-weekly payment is $%.2lf.\n", payment);
            break;
        case 3:
            printf("Please enter the interest rate: ");
            scanf("%lf", &rate);
            printf("Please enter the term in years: ");
            scanf("%d", &term);
            payment = principal * rate / (1 - pow(1 + rate, -term * 52));
            printf("Your weekly payment is $%.2lf.\n", payment);
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}