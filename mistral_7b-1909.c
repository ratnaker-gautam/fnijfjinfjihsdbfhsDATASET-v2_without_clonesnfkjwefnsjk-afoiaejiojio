//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double principal;
    double annual_rate;
    int term_years;
    double monthly_payment;
} loan_t;

void print_loan_details(loan_t loan) {
    printf("Principal: $%.2f\n", loan.principal);
    printf("Annual Interest Rate: %.2f%%\n", loan.annual_rate);
    printf("Term (Years): %d\n", loan.term_years);
    printf("Monthly Payment: $%.2f\n", loan.monthly_payment);
}

loan_t calculate_mortgage(double principal, double annual_rate, int term_years) {
    double monthly_rate, monthly_payment;
    int num_payments;

    num_payments = term_years * 12;
    monthly_rate = annual_rate / 12 / 100;

    monthly_payment = pow(1 + monthly_rate, num_payments) * monthly_rate * principal / (pow(1 + monthly_rate, num_payments) - 1);

    loan_t loan = {principal, annual_rate, term_years, monthly_payment};

    return loan;
}

int main() {
    char choice;
    FILE *file;
    loan_t loan;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("1. Manual Input\n");
    printf("2. Read from File\n");
    printf("Enter your choice: ");
    scanf("%c", &choice);

    if (choice == '1') {
        printf("Enter Principal Amount: $");
        scanf("%lf", &loan.principal);
        printf("Enter Annual Interest Rate: %%", &loan.annual_rate);
        scanf("%lf", &loan.annual_rate);
        printf("Enter Loan Term (Years): ");
        scanf("%d", &loan.term_years);

        loan = calculate_mortgage(loan.principal, loan.annual_rate, loan.term_years);
        print_loan_details(loan);
    } else if (choice == '2') {
        file = fopen("loans.txt", "r");

        if (file == NULL) {
            printf("Error opening file.\n");
            return 1;
        }

        fscanf(file, "%lf %lf %d", &loan.principal, &loan.annual_rate, &loan.term_years);
        loan = calculate_mortgage(loan.principal, loan.annual_rate, loan.term_years);
        print_loan_details(loan);

        fclose(file);
    } else {
        printf("Invalid choice.\n");
    }

    return 0;
}