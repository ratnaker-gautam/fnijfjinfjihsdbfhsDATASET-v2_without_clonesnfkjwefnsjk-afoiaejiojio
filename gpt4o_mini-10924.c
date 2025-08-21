//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: imaginative
#include <stdio.h>
#include <math.h>

void welcome_message() {
    printf("***************************************************\n");
    printf("      Welcome to the Magical Mortgage Calculator!   \n");
    printf("***************************************************\n");
    printf("Here we'll conjure up the secrets of your mortgage with a sprinkle of math dust!\n\n");
}

float calculate_monthly_payment(float principal, float annual_rate, int years) {
    float monthly_rate = annual_rate / 100 / 12;
    int num_payments = years * 12;
    return (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_payments));
}

void display_amortization_schedule(float principal, float annual_rate, int years) {
    float monthly_payment = calculate_monthly_payment(principal, annual_rate, years);
    float balance = principal;
    float monthly_rate = annual_rate / 100 / 12;

    printf("\nAmortization Schedule:\n");
    printf("---------------------------------------------------\n");
    printf("Payment No |   Payment   |   Interest   |   Principal  |   Balance   \n");
    printf("---------------------------------------------------\n");

    for (int i = 1; i <= years * 12; i++) {
        float interest_payment = balance * monthly_rate;
        float principal_payment = monthly_payment - interest_payment;
        balance -= principal_payment;

        printf("    %3d    | %11.2f | %11.2f | %11.2f | %11.2f \n", 
                i, monthly_payment, interest_payment, principal_payment, balance);
    }
    printf("---------------------------------------------------\n");
}

void say_goodbye() {
    printf("\nThank you for using the Magical Mortgage Calculator!\n");
    printf("We wish you good fortune in your home journey, dear wizard!\n");
    printf("***************************************************\n");
}

int main() {
    welcome_message();
    
    float loan_amount;
    float interest_rate;
    int loan_term;

    printf("Enter the loan amount: ");
    scanf("%f", &loan_amount);
    
    printf("Enter the annual interest rate (in %%): ");
    scanf("%f", &interest_rate);
    
    printf("Enter the loan term (in years): ");
    scanf("%d", &loan_term);

    float monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, loan_term);
    
    printf("\nYour monthly payment is: $%.2f\n", monthly_payment);
    
    display_amortization_schedule(loan_amount, interest_rate, loan_term);
    
    say_goodbye();

    return 0;
}