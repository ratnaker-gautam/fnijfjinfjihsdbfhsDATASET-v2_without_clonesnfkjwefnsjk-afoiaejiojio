//Falcon2-11B DATASET v1.0 Category: Mortgage Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

// Struct to store loan parameters
struct Loan {
    double principal;
    double interest_rate;
    int loan_term;
    int number_of_payments;
};

// Function to calculate monthly payment
double calculate_payment(double principal, double interest_rate, int loan_term) {
    return principal * interest_rate / (1 - pow((1 + interest_rate / 12), -loan_term));
}

// Function to calculate total number of payments
int calculate_number_of_payments(double principal, double interest_rate, int loan_term) {
    return round((log(principal / calculate_payment(principal, interest_rate, loan_term)) / log(1 + interest_rate / 12)));
}

// Function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, int loan_term) {
    return principal * (pow((1 + interest_rate / 12), loan_term) - 1);
}

// Function to calculate mortgage payments
void calculate_mortgage(struct Loan loan) {
    double payment = calculate_payment(loan.principal, loan.interest_rate, loan.loan_term);
    int number_of_payments = calculate_number_of_payments(loan.principal, loan.interest_rate, loan.loan_term);
    double total_interest = calculate_total_interest(loan.principal, loan.interest_rate, loan.loan_term);

    printf("Monthly payment: %.2f\n", payment);
    printf("Number of payments: %d\n", number_of_payments);
    printf("Total interest paid: %.2f\n", total_interest);
}

// Function to calculate amortization schedule
void calculate_amortization(struct Loan loan) {
    int payment_number = 1;
    double balance = loan.principal;
    double interest = calculate_payment(loan.principal, loan.interest_rate, loan.loan_term);

    printf("Amortization Schedule:\n");
    printf("Payment Number  Balance  Interest\n");
    printf("%-3d %.2f %.2f\n", payment_number, balance, interest);

    while (balance > 0) {
        balance -= interest;
        interest = calculate_payment(balance, loan.interest_rate, loan.loan_term);
        payment_number++;

        printf("%-3d %.2f %.2f\n", payment_number, balance, interest);
    }
}

// Function to print menu
void print_menu() {
    printf("1. Calculate monthly payment\n");
    printf("2. Calculate number of payments\n");
    printf("3. Calculate total interest paid\n");
    printf("4. Calculate amortization schedule\n");
    printf("5. Exit\n");
}

// Function to handle user input
int get_user_input() {
    int choice;

    printf("Enter your choice: ");
    scanf("%d", &choice);

    return choice;
}

// Main program
int main() {
    struct Loan loan;

    printf("Enter loan principal: ");
    scanf("%lf", &loan.principal);

    printf("Enter interest rate: ");
    scanf("%lf", &loan.interest_rate);

    printf("Enter loan term: ");
    scanf("%d", &loan.loan_term);

    printf("\n");

    print_menu();
    int choice = get_user_input();

    while (choice!= 5) {
        switch (choice) {
            case 1:
                calculate_mortgage(loan);
                break;
            case 2:
                printf("Number of payments: %d\n", calculate_number_of_payments(loan.principal, loan.interest_rate, loan.loan_term));
                break;
            case 3:
                printf("Total interest paid: %.2f\n", calculate_total_interest(loan.principal, loan.interest_rate, loan.loan_term));
                break;
            case 4:
                calculate_amortization(loan);
                break;
            default:
                printf("Invalid choice\n");
        }

        printf("\n");
        print_menu();
        choice = get_user_input();
    }

    return 0;
}