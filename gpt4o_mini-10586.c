//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: complete
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculate_monthly_payment(double principal, double annual_interest_rate, int years) {
    double monthly_interest_rate = annual_interest_rate / 12 / 100;
    int total_payments = years * 12;
    
    double payment = principal * (monthly_interest_rate * pow(1 + monthly_interest_rate, total_payments)) /
                     (pow(1 + monthly_interest_rate, total_payments) - 1);
    return payment;
}

// Function to display mortgage payment schedule
void display_schedule(double principal, double annual_interest_rate, int years) {
    double monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, years);
    double monthly_interest_rate = annual_interest_rate / 12 / 100;
    int total_payments = years * 12;

    printf("\nMonthly Payment Schedule:\n");
    printf("---------------------------------------------------------------\n");
    printf("%-15s %-15s %-15s %-15s %-15s\n", "Payment#", "Principal", "Interest", "Total Payment", "Remaining Balance");
    
    double remaining_balance = principal;

    for (int i = 1; i <= total_payments; i++) {
        double interest_payment = remaining_balance * monthly_interest_rate;
        double principal_payment = monthly_payment - interest_payment;
        remaining_balance -= principal_payment;

        printf("%-15d $%-14.2f $%-14.2f $%-14.2f $%-14.2f\n", i, principal_payment, interest_payment,
               monthly_payment, remaining_balance < 0 ? 0 : remaining_balance);
    }
}

// Function to validate input for years
int validate_years(int years) {
    if (years < 1 || years > 30) {
        printf("Invalid number of years. Please enter a value between 1 and 30.\n");
        return 0;
    }
    return 1;
}

int main() {
    double principal;
    double annual_interest_rate;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");
    
    // Get the principal amount
    printf("Enter the loan principal amount: $");
    scanf("%lf", &principal);

    // Get the annual interest rate
    printf("Enter the annual interest rate (%%): ");
    scanf("%lf", &annual_interest_rate);

    // Get the number of years for the loan
    printf("Enter the number of years for the loan (1-30): ");
    scanf("%d", &years);

    // Validate the years input
    while (!validate_years(years)) {
        printf("Enter the number of years for the loan (1-30): ");
        scanf("%d", &years);
    }

    // Calculate and display the monthly payment
    double monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, years);
    printf("\nMonthly Payment: $%.2f\n", monthly_payment);

    // Display the payment schedule
    display_schedule(principal, annual_interest_rate, years);

    printf("\nThank you for using the Mortgage Calculator!\n");
    
    return 0;
}