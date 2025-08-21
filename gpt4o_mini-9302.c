//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: optimized
#include <stdio.h>
#include <math.h>

void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

double calculate_monthly_payment(double loan_amount, double annual_rate, int loan_term_years) {
    double monthly_rate = annual_rate / 100 / 12;
    int number_of_payments = loan_term_years * 12;

    double monthly_payment = (loan_amount * monthly_rate) / (1 - pow(1 + monthly_rate, -number_of_payments));
    
    return monthly_payment;
}

void display_amortization_schedule(double loan_amount, double annual_rate, int loan_term_years) {
    double monthly_payment = calculate_monthly_payment(loan_amount, annual_rate, loan_term_years);
    double monthly_rate = annual_rate / 100 / 12;
    
    printf("\nAmortization Schedule:\n");
    printf("----------------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-10s %-10s %-10s\n", "Payment#", "Principal", "Interest", "Total", "Balance", "Cumulative Interest");
    printf("----------------------------------------------------------\n");
    
    double balance = loan_amount;
    double cumulative_interest = 0.0;

    for (int i = 1; i <= loan_term_years * 12; i++) {
        double interest = balance * monthly_rate;
        double principal = monthly_payment - interest;
        balance -= principal;

        cumulative_interest += interest;

        printf("%-10d %-10.2f %-10.2f %-10.2f %-10.2f %-10.2f\n", 
                i, principal, interest, monthly_payment, balance, cumulative_interest);
    }
    printf("----------------------------------------------------------\n");
}

int main() {
    double loan_amount;
    double annual_rate;
    int loan_term_years;

    printf("Welcome to the Mortgage Calculator!\n");

    // Getting user input
    printf("Enter Loan Amount ($): ");
    while (scanf("%lf", &loan_amount) != 1 || loan_amount <= 0) {
        clear_buffer();
        printf("Invalid input. Please enter a positive number for loan amount: ");
    }
    
    printf("Enter Annual Interest Rate (%%): ");
    while (scanf("%lf", &annual_rate) != 1 || annual_rate < 0) {
        clear_buffer();
        printf("Invalid input. Please enter a non-negative number for interest rate: ");
    }

    printf("Enter Loan Term (in Years): ");
    while (scanf("%d", &loan_term_years) != 1 || loan_term_years <= 0) {
        clear_buffer();
        printf("Invalid input. Please enter a positive number for loan term (in years): ");
    }

    // Calculate monthly payment
    double monthly_payment = calculate_monthly_payment(loan_amount, annual_rate, loan_term_years);
    
    // Display monthly payment
    printf("\nMonthly Payment: $%.2f\n\n", monthly_payment);
    
    // Display amortization schedule
    display_amortization_schedule(loan_amount, annual_rate, loan_term_years);

    printf("Thank you for using the Mortgage Calculator!\n");

    return 0;
}