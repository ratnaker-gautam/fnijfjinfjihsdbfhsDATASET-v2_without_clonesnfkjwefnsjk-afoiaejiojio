//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Function prototypes
void calculate_mortgage(double principal, double annual_rate, int years);
void display_amortization_schedule(double principal, double monthly_payment, int total_payments, double annual_rate);

int main() {
    double principal; // Loan amount
    double annual_rate; // Annual interest rate (in percentage)
    int years; // Duration of the loan in years

    // User input
    printf("Enter the loan amount (Principal): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percent): ");
    scanf("%lf", &annual_rate);
    
    printf("Enter the loan duration (in years): ");
    scanf("%d", &years);

    // Calculate mortgage details
    calculate_mortgage(principal, annual_rate, years);

    return 0;
}

// Function to calculate monthly mortgage payment and display the schedule
void calculate_mortgage(double principal, double annual_rate, int years) {
    // Converting annual rate into a monthly and percentage
    double monthly_rate = (annual_rate / 100) / 12;
    int total_payments = years * 12; // Total number of monthly payments

    // Monthly payment formula
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -total_payments));

    // Display results
    printf("\nThe monthly payment for your mortgage is: %.2f\n", monthly_payment);
    printf("Total payments over the course of the loan: %.2f\n", monthly_payment * total_payments);

    // Display amortization schedule
    display_amortization_schedule(principal, monthly_payment, total_payments, annual_rate);
}

// Function to display the amortization schedule
void display_amortization_schedule(double principal, double monthly_payment, int total_payments, double annual_rate) {
    double remaining_balance = principal;
    double monthly_rate = (annual_rate / 100) / 12;

    printf("\nAmortization Schedule:\n");
    printf("Payment No.\tPayment\t\tPrincipal\tInterest\tBalance\n");
    printf("---------------------------------------------------\n");

    for (int month = 1; month <= total_payments; month++) {
        double interest_payment = remaining_balance * monthly_rate;
        double principal_payment = monthly_payment - interest_payment;
        remaining_balance -= principal_payment;

        // Displaying current month details
        printf("%-12d%-15.2f%-15.2f%-15.2f%.2f\n",
               month,
               monthly_payment,
               principal_payment,
               interest_payment,
               remaining_balance < 0 ? 0 : remaining_balance); // Remaining balance should not go negative
    }
}