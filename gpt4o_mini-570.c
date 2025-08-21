//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: optimized
#include <stdio.h>
#include <math.h>

// Function prototypes
void calculate_monthly_payment(double principal, double annual_interest_rate, int loan_term_years);
void display_amortization_schedule(double principal, double annual_interest_rate, int loan_term_years);

int main() {
    double principal;
    double annual_interest_rate;
    int loan_term_years;

    // Input the loan information from the user
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount (loan amount): ");
    scanf("%lf", &principal);
    
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", &annual_interest_rate);
    
    printf("Please enter the loan term (in years): ");
    scanf("%d", &loan_term_years);

    // Calculate and display the monthly payment
    printf("\nCalculating your monthly payment...\n");
    calculate_monthly_payment(principal, annual_interest_rate, loan_term_years);

    // Ask the user if they want to see the amortization schedule
    char choice;
    printf("\nWould you like to see the amortization schedule? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        display_amortization_schedule(principal, annual_interest_rate, loan_term_years);
    } else {
        printf("Thank you for using the Mortgage Calculator!\n");
    }

    return 0;
}

// Function to calculate monthly payment
void calculate_monthly_payment(double principal, double annual_interest_rate, int loan_term_years) {
    double monthly_interest_rate = (annual_interest_rate / 100) / 12;
    int number_of_payments = loan_term_years * 12;

    if (annual_interest_rate == 0) {
        // Handle the case of a 0% interest rate
        double monthly_payment = principal / number_of_payments;
        printf("Your monthly payment is: %.2f\n", monthly_payment);
    } else {
        double monthly_payment = (principal * monthly_interest_rate) / 
                                 (1 - pow(1 + monthly_interest_rate, -number_of_payments));
        printf("Your monthly payment is: %.2f\n", monthly_payment);
    }
}

// Function to display amortization schedule
void display_amortization_schedule(double principal, double annual_interest_rate, int loan_term_years) {
    double monthly_interest_rate = (annual_interest_rate / 100) / 12;
    int number_of_payments = loan_term_years * 12;
    
    double monthly_payment = (principal * monthly_interest_rate) / 
                             (1 - pow(1 + monthly_interest_rate, -number_of_payments));
    
    double remaining_balance = principal;
    double interest_paid, principal_paid;

    printf("\nAmortization Schedule:\n");
    printf("Payment\t\tInterest Paid\tPrincipal Paid\tRemaining Balance\n");

    for (int i = 1; i <= number_of_payments; i++) {
        interest_paid = remaining_balance * monthly_interest_rate;
        principal_paid = monthly_payment - interest_paid;
        remaining_balance -= principal_paid;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\n", 
               i, interest_paid, principal_paid, remaining_balance >= 0 ? remaining_balance : 0);
    }
}