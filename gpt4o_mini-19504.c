//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: mind-bending
#include <stdio.h>
#include <math.h>

void greet_user() {
    printf("***********************************************\n");
    printf("*        Welcome to the Mortgage Odyssey!     *\n");
    printf("*     A whimsical journey into the unknown!   *\n");
    printf("***********************************************\n\n");
}

double calculate_monthly_payment(double principal, double annual_rate, int years) {
    double monthly_rate = annual_rate / 100 / 12;
    int number_of_payments = years * 12;

    double numerator = monthly_rate * pow(1 + monthly_rate, number_of_payments);
    double denominator = pow(1 + monthly_rate, number_of_payments) - 1;

    return principal * (numerator / denominator);
}

void display_payment_schedule(double principal, double monthly_payment, double annual_rate, int years) {
    double remaining_balance = principal;
    double monthly_rate = annual_rate / 100 / 12;

    printf("\n--- Enchanted Payment Schedule ---\n");
    printf("Month\tPayment\t\tInterest\tPrincipal\tRemaining Balance\n");

    for (int month = 1; month <= years * 12; month++) {
        double interest = remaining_balance * monthly_rate;
        double principal_payment = monthly_payment - interest;
        remaining_balance -= principal_payment;

        printf("%d\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n",
               month, monthly_payment, interest, principal_payment, remaining_balance);
    }
    printf("***********************************\n");
}

void ask_user_for_input(double *principal, double *annual_rate, int *years) {
    printf("Enter the principal amount (e.g., 250000): ");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (e.g., 5.0): ");
    scanf("%lf", annual_rate);
    
    printf("Enter the number of years for the mortgage (e.g., 30): ");
    scanf("%d", years);
}

int main() {
    double principal = 0.0;
    double annual_rate = 0.0;
    int years = 0;

    greet_user();
    ask_user_for_input(&principal, &annual_rate, &years);

    double monthly_payment = calculate_monthly_payment(principal, annual_rate, years);

    printf("\nYour enchanting monthly payment is: %.2f\n", monthly_payment);
    display_payment_schedule(principal, monthly_payment, annual_rate, years);

    return 0;
}