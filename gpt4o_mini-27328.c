//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: future-proof
#include <stdio.h>
#include <math.h>

#define MONTHS_IN_YEAR 12

// Function prototypes
void display_menu();
void calculate_mortgage();
void clear_input_buffer();

int main() {
    int choice;

    do {
        display_menu();
        printf("Select an option (1-3): ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                calculate_mortgage();
                break;
            case 2:
                printf("Option to view payment schedule is coming soon!\n");
                break;
            case 3:
                printf("Exiting the Mortgage Calculator. Goodbye!\n");
                break;
            default:
                printf("Invalid option! Please choose a valid menu item.\n");
                break;
        }
    } while (choice != 3);

    return 0;
}

void display_menu() {
    printf("\n--- Mortgage Calculator ---\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. View Payment Schedule (Coming Soon)\n");
    printf("3. Exit\n");
}

// Function to calculate the monthly mortgage payment
void calculate_mortgage() {
    double principal, annual_interest_rate, monthly_payment;
    int number_of_payments;

    // Input for loan amount
    printf("Enter the principal loan amount: $");
    scanf("%lf", &principal);
    
    // Input for annual interest rate
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annual_interest_rate);
    
    // Input for loan term in years
    printf("Enter the term of the loan in years: ");
    scanf("%d", &number_of_payments);
    
    // Convert annual interest rate to monthly and percentage to decimal
    double monthly_interest_rate = (annual_interest_rate / 100) / MONTHS_IN_YEAR;
    number_of_payments *= MONTHS_IN_YEAR; // Convert years to months

    // Calculate monthly payment using the formula
    if (annual_interest_rate > 0) {
        monthly_payment = principal * (monthly_interest_rate * pow(1 + monthly_interest_rate, number_of_payments)) / 
                          (pow(1 + monthly_interest_rate, number_of_payments) - 1);
    } else {
        // If interest rate is 0, payment is simply principal / number of payments
        monthly_payment = principal / number_of_payments;
    }

    // Display the result
    printf("\nMonthly Payment: $%.2f\n", monthly_payment);
}

// Function to clear input buffer in case of invalid input
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}