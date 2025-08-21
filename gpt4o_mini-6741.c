//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: future-proof
#include <stdio.h>
#include <math.h>

#define MAX_YEARS 30
#define MAX_PAYMENTS 360

void calculateMonthlyPayment(double principal, double annualRate, int years, double *monthlyPayment);
void generateAmortizationSchedule(double principal, double annualRate, int years);

int main() {
    double principal, annualRate, monthlyPayment;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Enter the loan amount (principal): $");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (as a percentage, e.g., 5 for 5%%): ");
    scanf("%lf", &annualRate);
    annualRate /= 100; // Convert percentage to decimal

    printf("Enter the loan term (in years, up to %d years): ", MAX_YEARS);
    scanf("%d", &years);

    // Validation of years input
    if (years < 1 || years > MAX_YEARS) {
        printf("Invalid number of years. Please enter a value between 1 and %d.\n", MAX_YEARS);
        return 1;
    }

    // Calculate monthly payment
    calculateMonthlyPayment(principal, annualRate, years, &monthlyPayment);
    printf("Your monthly payment is: $%.2lf\n", monthlyPayment);

    char generateSchedule;
    printf("Would you like to see the amortization schedule? (y/n): ");
    getchar(); // Clear buffer
    scanf("%c", &generateSchedule);

    if (generateSchedule == 'y' || generateSchedule == 'Y') {
        generateAmortizationSchedule(principal, annualRate, years);
    } else {
        printf("Thank you for using the Mortgage Calculator!\n");
    }

    return 0;
}

void calculateMonthlyPayment(double principal, double annualRate, int years, double *monthlyPayment) {
    double monthlyRate = annualRate / 12.0;
    int totalPayments = years * 12;

    *monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
}

void generateAmortizationSchedule(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 12.0;
    int totalPayments = years * 12;
    double monthlyPayment, balance = principal;
    double interest, principalPayment;

    calculateMonthlyPayment(principal, annualRate, years, &monthlyPayment);
    
    printf("\nAmortization Schedule:\n");
    printf("%-10s%-15s%-15s%-15s%-15s\n", "Payment#", "Payment", "Principal", "Interest", "Balance");
    printf("---------------------------------------------------------\n");

    for (int payment = 1; payment <= totalPayments; payment++) {
        interest = balance * monthlyRate;
        principalPayment = monthlyPayment - interest;
        balance -= principalPayment;

        printf("%-10d$%-14.2lf$%-14.2lf$%-14.2lf$%-14.2lf\n", payment, monthlyPayment, principalPayment, interest, balance < 0 ? 0 : balance);
    }

    printf("---------------------------------------------------------\n");
}