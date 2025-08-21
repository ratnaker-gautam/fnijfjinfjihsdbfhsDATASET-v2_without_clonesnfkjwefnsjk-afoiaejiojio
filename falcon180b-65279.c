//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: satisfied
#include <stdio.h>
#include <math.h>

int main() {
    double principal, rate, term, payment, total_interest, monthly_interest;
    int choice;

    printf("Welcome to the Mortgage Calculator\n");
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Please enter the interest rate (in percentage): ");
    scanf("%lf", &rate);

    printf("Please enter the term of the mortgage (in years): ");
    scanf("%lf", &term);

    printf("\n");

    do {
        printf("Please choose an option:\n");
        printf("1. Calculate monthly payment\n");
        printf("2. Calculate total interest paid\n");
        printf("3. Calculate monthly interest paid\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                payment = (principal * rate / (1 - pow(1 + rate, -term))) / 12;
                printf("Your monthly payment is: $%.2lf\n", payment);
                break;

            case 2:
                total_interest = principal * rate * term;
                printf("The total interest paid is: $%.2lf\n", total_interest);
                break;

            case 3:
                monthly_interest = rate / 12;
                printf("The monthly interest paid is: $%.2lf\n", monthly_interest);
                break;

            case 4:
                printf("Thank you for using the Mortgage Calculator\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while(choice!= 4);

    return 0;
}