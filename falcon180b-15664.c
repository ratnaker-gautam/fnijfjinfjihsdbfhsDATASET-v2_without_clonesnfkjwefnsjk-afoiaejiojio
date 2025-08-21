//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int choice;
    double principal, rate, time;
    char ch;

    do {
        printf("Cyberpunk Mortgage Calculator\n\n");
        printf("1. Calculate monthly payment\n");
        printf("2. Calculate total interest\n");
        printf("3. Calculate total cost\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter principal amount: ");
                scanf("%lf", &principal);
                printf("Enter interest rate: ");
                scanf("%lf", &rate);
                printf("Enter time in years: ");
                scanf("%lf", &time);
                printf("Monthly Payment: $%.2lf\n", principal * rate * pow(1 + rate, time) / (pow(1 + rate, time) - 1));
                break;
            case 2:
                printf("Enter principal amount: ");
                scanf("%lf", &principal);
                printf("Enter interest rate: ");
                scanf("%lf", &rate);
                printf("Enter time in years: ");
                scanf("%lf", &time);
                printf("Total Interest: $%.2lf\n", principal * rate * time);
                break;
            case 3:
                printf("Enter principal amount: ");
                scanf("%lf", &principal);
                printf("Enter interest rate: ");
                scanf("%lf", &rate);
                printf("Enter time in years: ");
                scanf("%lf", &time);
                printf("Total Cost: $%.2lf\n", principal + principal * rate * time);
                break;
            case 4:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }

        printf("\nPress any key to continue...\n");
        scanf(" %c", &ch);
    } while(ch!= 'q');

    return 0;
}