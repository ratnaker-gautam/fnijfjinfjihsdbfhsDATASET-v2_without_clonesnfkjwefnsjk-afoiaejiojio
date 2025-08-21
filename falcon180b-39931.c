//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: immersive
#include <stdio.h>

#define PI 3.14159265358979323846

int main() {
    double principal, rate, term, payment, interest;
    int choice;
    char answer;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Please enter the interest rate: ");
    scanf("%lf", &rate);

    printf("Please enter the term of the mortgage in years: ");
    scanf("%d", &term);

    printf("Please choose a payment type:\n");
    printf("1. Monthly\n");
    printf("2. Bi-weekly\n");
    printf("3. Weekly\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            payment = (principal * rate * term) / (12 * (1 - pow((1 + rate / 12), -term)));
            printf("Your monthly payment is: $%.2lf\n", payment);
            break;
        case 2:
            payment = (principal * rate * term) / (26 * (1 - pow((1 + rate / 26), -term)));
            printf("Your bi-weekly payment is: $%.2lf\n", payment);
            break;
        case 3:
            payment = (principal * rate * term) / (52 * (1 - pow((1 + rate / 52), -term)));
            printf("Your weekly payment is: $%.2lf\n", payment);
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }

    printf("Would you like to calculate the total interest paid? (Y/N): ");
    scanf(" %c", &answer);

    if (answer == 'Y' || answer == 'y') {
        interest = principal * rate * term - principal;
        printf("The total interest paid is: $%.2lf\n", interest);
    }

    return 0;
}