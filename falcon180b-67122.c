//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: retro
#include <stdio.h>
#include <math.h>

int main() {
    double principal, rate, time, payment, total_payment, total_interest;
    int i, choice;

    printf("Welcome to the Retro Mortgage Calculator!\n");
    printf("Please enter the principal amount: $");
    scanf("%lf", &principal);

    printf("Please enter the interest rate (%): ");
    scanf("%lf", &rate);

    printf("Please enter the loan term (years): ");
    scanf("%d", &time);

    printf("Please choose a payment schedule:\n");
    printf("1. Monthly\n2. Bi-weekly\n3. Weekly\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            payment = principal * rate * pow(1 + rate, time) / (pow(1 + rate, time) - 1) * 12;
            total_payment = principal * pow(1 + rate, time) * 12;
            total_interest = total_payment - principal;
            printf("Your monthly payment is: $%.2f\n", payment);
            printf("Total payment over the loan term: $%.2f\n", total_payment);
            printf("Total interest paid over the loan term: $%.2f\n", total_interest);
            break;

        case 2:
            payment = principal * rate * pow(1 + rate, time) / (pow(1 + rate, time) - 1) * 26;
            total_payment = principal * pow(1 + rate, time) * 26;
            total_interest = total_payment - principal;
            printf("Your bi-weekly payment is: $%.2f\n", payment);
            printf("Total payment over the loan term: $%.2f\n", total_payment);
            printf("Total interest paid over the loan term: $%.2f\n", total_interest);
            break;

        case 3:
            payment = principal * rate * pow(1 + rate, time) / (pow(1 + rate, time) - 1) * 52;
            total_payment = principal * pow(1 + rate, time) * 52;
            total_interest = total_payment - principal;
            printf("Your weekly payment is: $%.2f\n", payment);
            printf("Total payment over the loan term: $%.2f\n", total_payment);
            printf("Total interest paid over the loan term: $%.2f\n", total_interest);
            break;

        default:
            printf("Invalid choice. Please try again.\n");
    }

    return 0;
}