//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: mind-bending
#include <stdio.h>
#include <math.h>

void display_header() {
    printf("===================================================\n");
    printf("                MORTGAGE MAGIC CALCULATOR               \n");
    printf("===================================================\n");
}

double calculate_monthly_payment(double principal, double annual_rate, int years) {
    double monthly_interest_rate = annual_rate / 100 / 12;
    int total_payments = years * 12;
    double monthly_payment;
    
    if (annual_rate == 0) {
        monthly_payment = principal / total_payments;
    } else {
        monthly_payment = (principal * monthly_interest_rate) / 
                          (1 - pow(1 + monthly_interest_rate, -total_payments));
    }
    
    return monthly_payment;
}

void display_calculations(double monthly_payment, double principal, double annual_rate, int years) {
    int total_payments = years * 12;
    double total_payment = monthly_payment * total_payments;
    double total_interest = total_payment - principal;

    printf("---------------------------------------------------\n");
    printf("            WIZARD RESULTS OF YOUR LOAN            \n");
    printf("---------------------------------------------------\n");
    printf("Your enchanted principal amount: $%.2f\n", principal);
    printf("Annual Celestial Rate: %.2f%%\n", annual_rate);
    printf("Duration of the Loan (in years): %d\n", years);
    printf("Your monthly potion payment will be: $%.2f\n", monthly_payment);
    printf("Total Payment to the mystical realm: $%.2f\n", total_payment);
    printf("Total Interest to the enchanting lender: $%.2f\n", total_interest);
    printf("---------------------------------------------------\n");
}

int main() {
    double principal, annual_rate;
    int years;

    display_header();

    printf("Enter the principle (loan amount): $");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in %%): ");
    scanf("%lf", &annual_rate);
    
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    if (principal <= 0 || annual_rate < 0 || years <= 0) {
        printf("Oh no! The values entered are not valid!\n");
        return 1;
    }

    double monthly_payment = calculate_monthly_payment(principal, annual_rate, years);
    
    display_calculations(monthly_payment, principal, annual_rate, years);
    
    printf("Thank you for using the Mortgage Magic Calculator!\n");
    printf("May your financial journey be prosperous and filled with golden moments!\n");
    
    return 0;
}