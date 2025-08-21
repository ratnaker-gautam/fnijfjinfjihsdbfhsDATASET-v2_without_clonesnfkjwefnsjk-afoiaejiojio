//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: mathematical
#include <stdio.h>
#include <math.h>

// function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int term) {
    return (principal * interest_rate / (1 - pow(1 + interest_rate, -term))) / 12;
}

// function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, int term) {
    return principal * interest_rate * term - principal;
}

// function to calculate amortization schedule
void generate_amortization_schedule(double principal, double interest_rate, int term) {
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = calculate_total_interest(principal, interest_rate, term);

    printf("Amortization Schedule:\n");
    printf("Term: %d months\n", term);
    printf("Principal: $%.2f\n", principal);
    printf("Interest Rate: %.2f%%\n", interest_rate * 100);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest Paid: $%.2f\n", total_interest);

    int i;
    for (i = 1; i <= term; i++) {
        double balance = principal - (i - 1) * monthly_payment;
        double interest = monthly_payment - (balance * interest_rate / 12);
        double principal_payment = monthly_payment - interest;

        printf("%d: Balance: $%.2f, Interest: $%.2f, Principal: $%.2f\n", i, balance, interest, principal_payment);
    }
}

int main() {
    double principal, interest_rate, term;

    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter term in months: ");
    scanf("%d", &term);

    generate_amortization_schedule(principal, interest_rate, term);

    return 0;
}