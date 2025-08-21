//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: accurate
#include <stdio.h>
#include <math.h>

void display_menu();
float calculate_monthly_payment(float principal, float annual_interest_rate, int years);
void get_user_input(float* principal, float* annual_interest_rate, int* years);
void print_amortization_schedule(float principal, float annual_interest_rate, int years, float monthly_payment);

int main() {
    float principal = 0.0;
    float annual_interest_rate = 0.0;
    int years = 0;
    char choice;

    do {
        display_menu();
        get_user_input(&principal, &annual_interest_rate, &years);

        if (principal > 0 && annual_interest_rate > 0 && years > 0) {
            float monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, years);
            printf("\nYour monthly payment is: %.2f\n", monthly_payment);
            print_amortization_schedule(principal, annual_interest_rate, years, monthly_payment);
        } else {
            printf("\nInvalid input. Please enter positive values.\n");
        }
        
        printf("\nDo you want to calculate again? (y/n): ");
        scanf(" %c", &choice);
        
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the Mortgage Calculator!\n");
    return 0;
}

void display_menu() {
    printf("\n========= Mortgage Calculator =========\n");
    printf("Please enter the following details:\n");
}

float calculate_monthly_payment(float principal, float annual_interest_rate, int years) {
    float monthly_interest_rate = (annual_interest_rate / 100) / 12;
    int number_of_payments = years * 12;

    return (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -number_of_payments));
}

void get_user_input(float* principal, float* annual_interest_rate, int* years) {
    printf("Enter the loan principal amount: $");
    scanf("%f", principal);
    printf("Enter the annual interest rate (as a percentage, e.g., 5 for 5%%): ");
    scanf("%f", annual_interest_rate);
    printf("Enter the loan term in years: ");
    scanf("%d", years);
}

void print_amortization_schedule(float principal, float annual_interest_rate, int years, float monthly_payment) {
    float monthly_interest_rate = (annual_interest_rate / 100) / 12;
    int number_of_payments = years * 12;
    float remaining_balance = principal;
    
    printf("\nAmortization Schedule:\n");
    printf("   Payment No.   Monthly Payment   Interest Paid   Principal Paid   Remaining Balance\n");
    printf("------------------------------------------------------------------------------------\n");
    
    for (int i = 1; i <= number_of_payments; i++) {
        float interest_paid = remaining_balance * monthly_interest_rate;
        float principal_paid = monthly_payment - interest_paid;
        remaining_balance -= principal_paid;

        printf("       %3d             %.2f         %.2f         %.2f          %.2f\n", 
                i, monthly_payment, interest_paid, principal_paid, remaining_balance > 0 ? remaining_balance : 0);
    }
    printf("------------------------------------------------------------------------------------\n");
}