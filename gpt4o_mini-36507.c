//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <math.h>

void prompt_for_details(double *principal, double *annual_rate, int *years);
void calculate_and_display_results(double principal, double annual_rate, int years);
void analyze_data(double monthly_payment, double total_payment, double total_interest);

int main() {
    printf("Welcome to the Sherlock Holmes Mortgage Calculator.\n");
    
    double principal, annual_rate;
    int years;
    
    // Prompt the user for mortgage details.
    prompt_for_details(&principal, &annual_rate, &years);
    
    // Calculate and display the results.
    calculate_and_display_results(principal, annual_rate, years);
    
    return 0;
}

void prompt_for_details(double *principal, double *annual_rate, int *years) {
    // The detective method of inquiry.
    printf("Pray, enlighten me with the principal amount (in currency): ");
    scanf("%lf", principal);
    
    printf("And what shall be the annual interest rate (in percentage): ");
    scanf("%lf", annual_rate);
    
    printf("Lastly, for how many years do you wish to engage in this monetary endeavor?: ");
    scanf("%d", years);
}

void calculate_and_display_results(double principal, double annual_rate, int years) {
    // The essence of arithmetic speaks wonders, my dear Watson.
    double monthly_rate = (annual_rate / 100) / 12;
    int total_payments = years * 12;

    // Mysterious equation of monthly payment derived from the principal.
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -total_payments));
    
    // The total payment and total interest computed with precision.
    double total_payment = monthly_payment * total_payments;
    double total_interest = total_payment - principal;

    // Record the findings.
    printf("\nYour calculated mortgage details are as follows:\n");
    printf("Monthly Payment: %.2f\n", monthly_payment);
    printf("Total Payment over %d years: %.2f\n", years, total_payment);
    printf("Total Interest Paid: %.2f\n", total_interest);

    // Further analysis to enrich our deductions.
    analyze_data(monthly_payment, total_payment, total_interest);
}

void analyze_data(double monthly_payment, double total_payment, double total_interest) {
    // A little insight into the deductions.
    printf("\nAnalysis of your financial obligations:\n");
    
    if (total_interest > 0) {
        printf("The interest accrued is significant; consider negotiating a better rate.\n");
    } else {
        printf("Curiously, there seem to be no interest obligations...\n");
    }
    
    if (monthly_payment > 0) {
        printf("Paying this monthly amount, you shall be free in the end.\n");
    }
    
    printf("Alas, always be wary of the burden of debts.\n");
}