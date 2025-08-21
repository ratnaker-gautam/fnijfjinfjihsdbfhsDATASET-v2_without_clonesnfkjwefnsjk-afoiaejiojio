//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int term) {
    double monthly_interest_rate = interest_rate / 1200;
    double monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -term * 12));
    return monthly_payment;
}

// Function to calculate total interest paid
double calculate_total_interest_paid(double principal, double interest_rate, int term) {
    double monthly_interest_rate = interest_rate / 1200;
    double monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -term * 12));
    double total_interest_paid = (monthly_payment * term * 12) - principal;
    return total_interest_paid;
}

int main() {
    double principal, interest_rate, term;
    int choice = 0;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);
    printf("Please enter the interest rate: ");
    scanf("%lf", &interest_rate);
    printf("Please enter the term (in years): ");
    scanf("%d", &term);

    while (choice!= 3) {
        printf("\nPlease choose an option:\n");
        printf("1. Calculate monthly payment\n");
        printf("2. Calculate total interest paid\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Your monthly payment is: $%.2lf\n", calculate_monthly_payment(principal, interest_rate, term));
                break;
            case 2:
                printf("The total interest paid is: $%.2lf\n", calculate_total_interest_paid(principal, interest_rate, term));
                break;
            case 3:
                printf("Thank you for using the Mortgage Calculator. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}