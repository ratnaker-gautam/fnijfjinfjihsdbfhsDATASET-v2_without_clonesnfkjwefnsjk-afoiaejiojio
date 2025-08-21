//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {

    double principal, rate, time, payment, interest;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("This program will help you calculate your monthly mortgage payments.\n");
    printf("Please enter the principal amount of your loan: ");
    scanf("%lf", &principal);

    printf("Please choose a payment plan:\n");
    printf("1. Monthly payments\n");
    printf("2. Bi-weekly payments\n");
    printf("3. Weekly payments\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Please enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);
            printf("Please enter the number of months for the loan: ");
            scanf("%d", &time);
            payment = (principal * rate) / (1 - pow(1 + rate, -time));
            printf("Your monthly payment is: $%.2lf\n", payment);
            break;
        case 2:
            printf("Please enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);
            printf("Please enter the number of months for the loan: ");
            scanf("%d", &time);
            payment = (principal * rate) / (1 - pow(1 + rate, -time * 2));
            printf("Your bi-weekly payment is: $%.2lf\n", payment);
            break;
        case 3:
            printf("Please enter the interest rate (as a decimal): ");
            scanf("%lf", &rate);
            printf("Please enter the number of weeks for the loan: ");
            scanf("%d", &time);
            payment = (principal * rate) / (1 - pow(1 + rate, -time));
            printf("Your weekly payment is: $%.2lf\n", payment);
            break;
        default:
            printf("Invalid payment plan selected.\n");
            break;
    }

    return 0;
}