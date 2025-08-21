//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOAN_AMOUNT 1000000 // Maximum loan amount
#define MAX_INTEREST_RATE 20 // Maximum interest rate
#define MAX_LOAN_TERM 30 // Maximum loan term in years

typedef struct {
    char name[50];
    double loan_amount;
    double interest_rate;
    int loan_term;
} Loan;

void print_header() {
    printf("+-----------------+\n");
    printf("| Mortgage Calculator |\n");
    printf("+-----------------+\n");
}

void print_menu() {
    printf("\n");
    printf("| 1. New Loan       |\n");
    printf("| 2. Loan Summary   |\n");
    printf("| 3. Exit           |\n");
    printf("\n");
}

void print_loan_summary(Loan loan) {
    printf("\n");
    printf("Name: %s\n", loan.name);
    printf("Loan Amount: $%.2f\n", loan.loan_amount);
    printf("Interest Rate: %.2f%%\n", loan.interest_rate * 100);
    printf("Loan Term: %d years\n", loan.loan_term);
    printf("Monthly Payment: $%.2f\n", loan.loan_amount * (loan.interest_rate / 1200) * pow(1 + (loan.interest_rate / 1200), loan.loan_term * 12));
    printf("\n");
}

int main() {
    int choice;
    Loan loan;

    do {
        print_header();
        print_menu();

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nNew Loan\n");

                printf("Enter your name: ");
                scanf(" %[^\n]", loan.name);

                printf("Enter loan amount (up to $%.0f): ", MAX_LOAN_AMOUNT);
                scanf("%lf", &loan.loan_amount);

                while (loan.loan_amount > MAX_LOAN_AMOUNT) {
                    printf("Loan amount must be $%.0f or less.\n", MAX_LOAN_AMOUNT);
                    printf("Enter loan amount: ");
                    scanf("%lf", &loan.loan_amount);
                }

                printf("Enter interest rate (up to %.0f%%): ", MAX_INTEREST_RATE);
                scanf("%lf", &loan.interest_rate);

                while (loan.interest_rate > MAX_INTEREST_RATE) {
                    printf("Interest rate must be %.0f%% or less.\n", MAX_INTEREST_RATE);
                    printf("Enter interest rate: ");
                    scanf("%lf", &loan.interest_rate);
                }

                printf("Enter loan term (up to %d years): ", MAX_LOAN_TERM);
                scanf("%d", &loan.loan_term);

                while (loan.loan_term > MAX_LOAN_TERM) {
                    printf("Loan term must be %d years or less.\n", MAX_LOAN_TERM);
                    printf("Enter loan term: ");
                    scanf("%d", &loan.loan_term);
                }

                printf("\nLoan Summary\n");
                print_loan_summary(loan);

                break;

            case 2:
                printf("\nLoan Summary\n");
                print_loan_summary(loan);

                break;

            case 3:
                printf("\nExiting...\n");

                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}