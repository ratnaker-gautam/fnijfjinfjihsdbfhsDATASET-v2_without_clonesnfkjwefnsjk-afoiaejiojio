//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <math.h>

double calculate_monthly_payment(double principal, double annual_rate, int years) {
    double monthly_rate = (annual_rate / 100) / 12;
    int months = years * 12;
    return (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -months));
}

void collect_input(double *principal, double *annual_rate, int *years) {
    printf("Enter loan amount ($): ");
    scanf("%lf", principal);
    printf("Enter annual interest rate (%%): ");
    scanf("%lf", annual_rate);
    printf("Enter loan term (years): ");
    scanf("%d", years);
}

void display_payment(double payment) {
    printf("Your monthly mortgage payment is: $%.2f\n", payment);
}

void display_payment_schedule(double principal, double annual_rate, int years) {
    double monthly_rate = (annual_rate / 100) / 12;
    int months = years * 12;
    double remaining_balance = principal;
    
    printf("\nPayment Schedule:\n");
    printf("Month\tPayment\t\tInterest\tPrincipal\tRemaining Balance\n");
    printf("--------------------------------------------------------------\n");
    
    for (int month = 1; month <= months; ++month) {
        double interest_payment = remaining_balance * monthly_rate;
        double payment = calculate_monthly_payment(principal, annual_rate, years);
        double principal_payment = payment - interest_payment;
        remaining_balance -= principal_payment;

        printf("%-7d$%-15.2f$%-15.2f$%-15.2f$%.2f\n", month, payment, interest_payment, principal_payment, remaining_balance);
    }
}

int main() {
    double principal, annual_rate;
    int years;

    collect_input(&principal, &annual_rate, &years);
    double payment = calculate_monthly_payment(principal, annual_rate, years);
    
    display_payment(payment);

    display_payment_schedule(principal, annual_rate, years);

    return 0;
}