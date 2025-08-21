//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double principal, rate, time, payment, interest;
    char choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount of your mortgage: ");
    scanf("%lf", &principal);

    printf("Please enter the annual interest rate of your mortgage (as a percentage): ");
    scanf("%lf", &rate);

    printf("Please enter the time period of your mortgage (in years): ");
    scanf("%lf", &time);

    payment = principal * rate * pow(1 + rate, time) / (1 - pow(1 + rate, time));
    interest = principal * rate * time - principal;

    printf("Your monthly mortgage payment is: $%.2lf\n", payment);
    printf("Total interest paid over the life of the mortgage: $%.2lf\n", interest);

    printf("Would you like to calculate another mortgage? (y/n): ");
    scanf(" %c", &choice);

    while (choice == 'y' || choice == 'Y') {
        printf("\nPlease enter the principal amount of your mortgage: ");
        scanf("%lf", &principal);

        printf("Please enter the annual interest rate of your mortgage (as a percentage): ");
        scanf("%lf", &rate);

        printf("Please enter the time period of your mortgage (in years): ");
        scanf("%lf", &time);

        payment = principal * rate * pow(1 + rate, time) / (1 - pow(1 + rate, time));
        interest = principal * rate * time - principal;

        printf("Your monthly mortgage payment is: $%.2lf\n", payment);
        printf("Total interest paid over the life of the mortgage: $%.2lf\n", interest);

        printf("Would you like to calculate another mortgage? (y/n): ");
        scanf(" %c", &choice);
    }

    return 0;
}