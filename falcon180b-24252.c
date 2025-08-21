//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: calm
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double principal, rate, term, payment, total_payment, total_interest;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Please enter the annual interest rate: ");
    scanf("%lf", &rate);

    printf("Please enter the loan term in years: ");
    scanf("%lf", &term);

    printf("Please choose a payment frequency:\n");
    printf("1. Monthly\n2. Bi-weekly\n3. Weekly\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            payment = principal * rate / (12 * (1 - pow(1 + rate / 12, -term * 12)));
            total_payment = payment * term * 12;
            total_interest = total_payment - principal;
            printf("Your monthly payment is: $%.2lf\n", payment);
            printf("Your total payment is: $%.2lf\n", total_payment);
            printf("Your total interest is: $%.2lf\n", total_interest);
            break;
        case 2:
            payment = principal * rate / (26 * (1 - pow(1 + rate / 26, -term * 26)));
            total_payment = payment * term * 26;
            total_interest = total_payment - principal;
            printf("Your bi-weekly payment is: $%.2lf\n", payment);
            printf("Your total payment is: $%.2lf\n", total_payment);
            printf("Your total interest is: $%.2lf\n", total_interest);
            break;
        case 3:
            payment = principal * rate / (52 * (1 - pow(1 + rate / 52, -term * 52)));
            total_payment = payment * term * 52;
            total_interest = total_payment - principal;
            printf("Your weekly payment is: $%.2lf\n", payment);
            printf("Your total payment is: $%.2lf\n", total_payment);
            printf("Your total interest is: $%.2lf\n", total_interest);
            break;
        default:
            printf("Invalid payment frequency.\n");
    }

    return 0;
}