//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: inquisitive
#include <stdio.h>
#include <math.h>

void display_welcome_message() {
    printf("Welcome to the inquisitive Mortgage Calculator!\n");
    printf("Let's calculate what your monthly mortgage payment will be.\n");
    printf("But first, let me ask you a few questions...\n");
}

float ask_user_for_float(const char *question) {
    float value;
    printf("%s", question);
    scanf("%f", &value);
    return value;
}

int ask_user_for_int(const char *question) {
    int value;
    printf("%s", question);
    scanf("%d", &value);
    return value;
}

float calculate_monthly_payment(float principal, float annual_rate, int years) {
    float monthly_rate = (annual_rate / 100) / 12;
    int number_of_payments = years * 12;

    if (annual_rate == 0) {
        return principal / number_of_payments;
    }
    
    float monthly_payment = (principal * monthly_rate) / (1 - pow((1 + monthly_rate), -number_of_payments));
    return monthly_payment;
}

void display_payment_summary(float principal, float annual_rate, int years, float monthly_payment) {
    printf("\n--- Mortgage Payment Summary ---\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annual_rate);
    printf("Loan Term (Years): %d\n", years);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
}

void calculate_amortization_schedule(float principal, float annual_rate, int years) {
    float monthly_rate = (annual_rate / 100) / 12;
    int number_of_payments = years * 12;
    float balance = principal;

    printf("\n--- Amortization Schedule ---\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "Payment#", "Principal", "Interest", "Total", "Balance");
    
    for (int i = 1; i <= number_of_payments; i++) {
        float interest = balance * monthly_rate;
        float principal_payment = calculate_monthly_payment(principal, annual_rate, years) - interest;
        
        if (balance < principal_payment) {
            principal_payment = balance;
        }

        balance -= principal_payment;

        printf("%-10d $%-10.2f $%-10.2f $%-10.2f $%-10.2f\n", 
                i, principal_payment, interest, principal_payment + interest, balance);
        
        if (balance < 0.01) {
            break; // Stop if balance is close to zero
        }
    }
}

int main() {
    display_welcome_message();

    float principal = ask_user_for_float("What is the mortgage principal amount? ($): ");
    float annual_rate = ask_user_for_float("What is the annual interest rate? (%): ");
    int years = ask_user_for_int("What is the term of the mortgage in years? ");

    float monthly_payment = calculate_monthly_payment(principal, annual_rate, years);

    display_payment_summary(principal, annual_rate, years, monthly_payment);
    calculate_amortization_schedule(principal, annual_rate, years);

    printf("\nThank you for using the inquisitive Mortgage Calculator!\n");
    return 0;
}