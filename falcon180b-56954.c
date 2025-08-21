//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    float principal, interest, rate, payment, total_payment, term;
    int choice;
    char ch;

    printf("Welcome to the Mortgage Calculator\n");
    printf("Enter 1 to calculate monthly payment\n");
    printf("Enter 2 to calculate total payment\n");
    printf("Enter 3 to calculate interest rate\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter principal amount: ");
            scanf("%f", &principal);
            printf("Enter interest rate: ");
            scanf("%f", &rate);
            printf("Enter term in years: ");
            scanf("%f", &term);

            payment = (principal * rate * pow((1 + rate), term)) / (pow((1 + rate), term) - 1);
            printf("Monthly payment: $%.2f\n", payment);
            break;

        case 2:
            printf("Enter principal amount: ");
            scanf("%f", &principal);
            printf("Enter interest rate: ");
            scanf("%f", &rate);
            printf("Enter term in years: ");
            scanf("%f", &term);

            total_payment = (principal * rate * term) / (1 - pow((1 + rate), -term));
            printf("Total payment: $%.2f\n", total_payment);
            break;

        case 3:
            printf("Enter principal amount: ");
            scanf("%f", &principal);
            printf("Enter term in years: ");
            scanf("%f", &term);

            rate = (log((principal * pow(1 + rate, term)) / (principal * term)) / term) * 12;
            printf("Interest rate: %.2f%%\n", rate);
            break;

        default:
            printf("Invalid choice\n");
            break;
    }

    printf("Press any key to exit\n");
    scanf("%c", &ch);

    return 0;
}