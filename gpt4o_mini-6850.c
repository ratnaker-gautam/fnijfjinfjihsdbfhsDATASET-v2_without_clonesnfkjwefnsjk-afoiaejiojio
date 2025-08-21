//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void clear_input_buffer();
double calculate_monthly_payment(double principal, double annual_rate, int terms);
void print_amortization_schedule(double principal, double annual_rate, int terms);

int main() {
    double principal = 0.0; // Total loan amount
    double annual_rate = 0.0; // Annual interest rate in percentage
    int terms = 0; // Duration of loan in months

    // User input for principal amount
    printf("Enter the principal amount of loan ($): ");
    while (1) {
        if (scanf("%lf", &principal) != 1 || principal <= 0) {
            printf("Please enter a positive number for the principal amount: ");
            clear_input_buffer();
        } else {
            break;
        }
    }
    
    // User input for annual interest rate
    printf("Enter the annual interest rate (in percentage): ");
    while (1) {
        if (scanf("%lf", &annual_rate) != 1 || annual_rate <= 0) {
            printf("Please enter a positive number for the interest rate: ");
            clear_input_buffer();
        } else {
            break;
        }
    }
    
    // User input for loan term in months
    printf("Enter the loan term (in months): ");
    while (1) {
        if (scanf("%d", &terms) != 1 || terms <= 0) {
            printf("Please enter a positive integer for the loan term: ");
            clear_input_buffer();
        } else {
            break;
        }
    }
    
    // Calculate monthly payment
    double monthly_payment = calculate_monthly_payment(principal, annual_rate, terms);
    
    // Display the monthly payment
    printf("Your monthly payment will be: $%.2f\n", monthly_payment);
    
    // Print amortization schedule
    print_amortization_schedule(principal, annual_rate, terms);

    return 0;
}

void clear_input_buffer() {
    while (getchar() != '\n'); // Clear the input buffer until newline
}

double calculate_monthly_payment(double principal, double annual_rate, int terms) {
    double monthly_rate = (annual_rate / 100) / 12; // Convert annual rate to a monthly fraction
    double denominator = pow((1 + monthly_rate), terms) - 1;
    return (monthly_rate + (monthly_rate / denominator)) * principal; // Formula for monthly payment
}

void print_amortization_schedule(double principal, double annual_rate, int terms) {
    double monthly_rate = (annual_rate / 100) / 12;
    double balance = principal;
    
    printf("\nAmortization Schedule:\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "Payment#", "Payment", "Principal", "Interest", "Balance");
    
    for (int i = 1; i <= terms; ++i) {
        double interest_payment = balance * monthly_rate; // Interest for the current balance
        double principal_payment = calculate_monthly_payment(principal, annual_rate, terms) - interest_payment; // Principal part
        balance -= principal_payment; // Remaining balance
        
        printf("%-10d $%-9.2f $%-9.2f $%-9.2f $%-9.2f\n", i, 
               calculate_monthly_payment(principal, annual_rate, terms), 
               principal_payment, interest_payment, balance);
        
        if (balance < 0) {
            balance = 0; // Ensuring balance does not go negative
        }
    }
}