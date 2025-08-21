//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: thoughtful
#include <stdio.h>
#include <math.h>

void display_menu() {
    printf("====================================================\n");
    printf("                 Mortgage Calculator                 \n");
    printf("====================================================\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Exit\n");
    printf("====================================================\n");
}

void calculate_mortgage() {
    double principal, annual_interest_rate, monthly_interest_rate;
    int years, months;
    
    // Input principal amount
    printf("Enter the loan amount (Principal): $");
    scanf("%lf", &principal);
    
    // Input annual interest rate
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annual_interest_rate);
    
    // Convert annual interest rate to a monthly interest rate
    monthly_interest_rate = (annual_interest_rate / 100) / 12;

    // Input the loan term in years
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);
    months = years * 12;  // Convert years to months

    // Calculate the monthly payment using the formula
    double monthly_payment;
    if (monthly_interest_rate == 0) {
        monthly_payment = principal / months;  // Handle case with no interest
    } else {
        monthly_payment = (principal * monthly_interest_rate) /
                          (1 - pow(1 + monthly_interest_rate, -months));
    }

    // Display the results
    printf("====================================================\n");
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("====================================================\n");
}

int main() {
    int choice;

    do {
        display_menu();
        printf("Choose an option (1 or 2): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                calculate_mortgage();
                break;

            case 2:
                printf("Thank you for using the Mortgage Calculator. Goodbye!\n");
                break;

            default:
                printf("Invalid option, please choose again.\n");
                break;
        }

    } while (choice != 2);

    return 0;
}