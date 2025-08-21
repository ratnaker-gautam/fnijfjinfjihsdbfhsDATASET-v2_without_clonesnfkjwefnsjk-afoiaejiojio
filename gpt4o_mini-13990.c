//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: random
#include <stdio.h>
#include <math.h>

void print_welcome_message() {
    printf("Welcome to the Magical Mortgage Calculator!\n");
    printf("Let us help you discover the home of your dreams.\n\n");
}

double calculate_monthly_payment(double principal, double annual_interest_rate, int years) {
    double monthly_interest_rate = annual_interest_rate / 100.0 / 12.0;
    int number_of_payments = years * 12;
    double payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -number_of_payments));
    return payment;
}

void collect_user_input(double *principal, double *annual_interest_rate, int *years) {
    printf("Please enter the amount you wish to borrow (Principal): $");
    scanf("%lf", principal);

    printf("Please enter the annual interest rate (in percent): ");
    scanf("%lf", annual_interest_rate);

    printf("Please enter the duration of the loan in years: ");
    scanf("%d", years);
}

void display_amortization_schedule(double principal, double monthly_payment, double annual_interest_rate, int years) {
    double monthly_interest_rate = annual_interest_rate / 100.0 / 12.0;
    int number_of_payments = years * 12;
    
    double balance = principal;
    
    printf("\nAmortization Schedule:\n");
    printf("------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-10s\n", "Payment#", "Principal", "Interest", "Balance");
    printf("------------------------------------------------\n");
    
    for (int i = 1; i <= number_of_payments; i++) {
        double interest = balance * monthly_interest_rate;
        double principal_payment = monthly_payment - interest;
        balance -= principal_payment;

        printf("%-10d $%-10.2f $%-10.2f $%-10.2f\n", i, principal_payment, interest, balance < 0 ? 0 : balance);
    }
}

int main() {
    double principal = 0.0;
    double annual_interest_rate = 0.0;
    int years = 0;
    
    print_welcome_message();
    collect_user_input(&principal, &annual_interest_rate, &years);
    
    double monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, years);
    
    printf("\nYour monthly payment will be: $%.2f\n", monthly_payment);
    
    display_amortization_schedule(principal, monthly_payment, annual_interest_rate, years);
    
    printf("\nThank you for using the Magical Mortgage Calculator! May your financial dreams come true!\n");
    
    return 0;
}