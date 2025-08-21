//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: happy
#include <stdio.h>
#include <math.h>

int main() {
    double principal, rate, term;
    int choice;

    printf("Welcome to the Happy Mortgage Calculator!\n\n");
    printf("Please enter the principal amount of your mortgage: $");
    scanf("%lf", &principal);

    printf("Please enter the annual interest rate (as a percentage): ");
    scanf("%lf", &rate);

    printf("Please enter the term of your mortgage (in years): ");
    scanf("%d", &term);

    printf("\n");

    while (1) {
        printf("What would you like to calculate?\n");
        printf("1. Monthly payment\n");
        printf("2. Total cost of mortgage\n");
        printf("3. Amortization schedule\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nYour monthly payment is: $%.2lf\n", principal * rate / (1 - pow(1 + rate, -term)) * 12);
                break;
            case 2:
                printf("\nThe total cost of your mortgage is: $%.2lf\n", principal * rate / (1 - pow(1 + rate, -term)) * term * 12);
                break;
            case 3:
                printf("\nAmortization Schedule:\n");
                printf("Month\tPayment\tPrincipal\tInterest\tBalance\n");
                for (int i = 1; i <= term * 12; i++) {
                    double balance = principal * pow(1 + rate, -i);
                    double interest = balance * rate / 12;
                    double principal_payment = balance - interest;
                    printf("%d\t$%.2lf\t$%.2lf\t$%.2lf\t$%.2lf\n", i, balance, principal_payment, interest, balance);
                }
                break;
            case 4:
                printf("\nThanks for using the Happy Mortgage Calculator! Have a wonderful day!\n");
                return 0;
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    }

    return 0;
}