//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: modular
#include <stdio.h>
#include <math.h>

#define PI 3.14159

int main() {
    float principal, rate, time, payment;
    int choice;

    printf("Welcome to the Mortgage Calculator\n");
    printf("Enter the principal amount: ");
    scanf("%f", &principal);
    printf("Enter the interest rate: ");
    scanf("%f", &rate);
    printf("Enter the time period in years: ");
    scanf("%f", &time);

    printf("\nChoose an option:\n");
    printf("1. Monthly Payment\n");
    printf("2. Total Interest\n");
    printf("3. Amortization Schedule\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            payment = (principal * rate / 12) * pow(1 + rate / 12, 12 * time);
            printf("\nMonthly Payment: $%.2f\n", payment);
            break;
        case 2:
            payment = (principal * rate / 12) * pow(1 + rate / 12, 12 * time) * time;
            printf("\nTotal Interest: $%.2f\n", payment - principal);
            break;
        case 3:
            printf("\nAmortization Schedule\n");
            printf("Month\t| Payment\t| Principal\t| Interest\t| Balance\n");
            printf("---------------------------------------------\n");
            for(int i = 1; i <= 12 * time; i++) {
                float balance = principal;
                float interest = balance * rate / 12;
                float principal_payment = payment - interest;
                balance -= principal_payment;
                printf("%d\t| $%.2f\t| $%.2f\t| $%.2f\t| $%.2f\n", i, payment, principal_payment, interest, balance);
            }
            break;
        default:
            printf("\nInvalid choice\n");
    }

    return 0;
}