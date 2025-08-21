//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: peaceful
#include <stdio.h>
#include <math.h>

void display_header() {
    printf("***********************************\n");
    printf("       Mortgage Calculator         \n");
    printf("***********************************\n");
}

double calculate_monthly_payment(double principal, double annual_rate, int years) {
    double monthly_rate = annual_rate / 100 / 12;
    int number_of_payments = years * 12;
    double monthly_payment;

    if (monthly_rate == 0) {
        monthly_payment = principal / number_of_payments;
    } else {
        monthly_payment = principal * (monthly_rate * pow(1 + monthly_rate, number_of_payments)) / 
                          (pow(1 + monthly_rate, number_of_payments) - 1);
    }
    
    return monthly_payment;
}

void get_loan_details(double *principal, double *annual_rate, int *years) {
    printf("Enter the loan principal amount: ");
    scanf("%lf", principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annual_rate);
    printf("Enter the loan term in years: ");
    scanf("%d", years);
}

void display_payment_schedule(double monthly_payment, int years) {
    printf("Your Monthly Payment is: %.2lf\n", monthly_payment);
    printf("\nPayment Schedule:\n");
    printf("Payment No.\tPrincipal Paid\tInterest Paid\tRemaining Balance\n");

    double remaining_balance = monthly_payment * 12 * years;
    double monthly_rate = monthly_payment / (1 - (1 / pow(1 + 0.05 / 100 / 12, years * 12)));

    for (int payment_no = 1; payment_no <= years * 12; payment_no++) {
        double interest_paid = remaining_balance * (0.05 / 100 / 12);
        double principal_paid = monthly_payment - interest_paid;
        remaining_balance -= principal_paid;

        printf("%d\t\t%.2lf\t\t%.2lf\t\t%.2lf\n", payment_no, principal_paid, interest_paid, remaining_balance);
    }
}

int main() {
    double principal;
    double annual_rate;
    int years;
    
    display_header();

    get_loan_details(&principal, &annual_rate, &years);
    
    double monthly_payment = calculate_monthly_payment(principal, annual_rate, years);
    
    display_payment_schedule(monthly_payment, years);

    printf("\nThank you for using the Mortgage Calculator!\n");
    printf("Wishing you peace of mind and financial success!\n");

    return 0;
}