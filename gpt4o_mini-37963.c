//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Cryptic
#include <stdio.h>
#include <math.h>

#define MAX_LEN 255

void displayInstructions() {
    printf("Welcome to the Cryptic Mortgage Calculator!\n");
    printf("Please provide the necessary inputs:\n");
    printf("1. Principal Amount (Loan):\n");
    printf("2. Annual Interest Rate (in percentage):\n");
    printf("3. Loan Term (in years):\n");
    printf("Calculations will be done as per standard mortgage amortization!\n");
}

float calculateMonthlyPayment(float principal, float annualRate, int years) {
    float monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;
    float numerator = principal * monthlyRate * pow(1 + monthlyRate, totalPayments);
    float denominator = pow(1 + monthlyRate, totalPayments) - 1;
    return numerator / denominator;
}

void getUserInput(float *principal, float *annualRate, int *years) {
    char input[MAX_LEN];

    printf("Enter principal amount: ");
    fgets(input, MAX_LEN, stdin);
    *principal = atof(input);

    printf("Enter annual interest rate: ");
    fgets(input, MAX_LEN, stdin);
    *annualRate = atof(input);

    printf("Enter loan term (in years): ");
    fgets(input, MAX_LEN, stdin);
    *years = atoi(input);
}

void printSchedule(float principal, float annualRate, int years) {
    float monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    float monthlyRate = annualRate / 100 / 12;
    float balance = principal;

    printf("\nAmortization Schedule:\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "Payment#", "Principal", "Interest", "Total", "Balance");

    for (int payment = 1; payment <= years * 12; payment++) {
        float interest = balance * monthlyRate;
        float principalPaid = monthlyPayment - interest;
        balance -= principalPaid;

        printf("%-10d %-10.2f %-10.2f %-10.2f %-10.2f\n", payment, principalPaid, interest, monthlyPayment, balance);
    }
}

int main() {
    float principal = 0.0, annualRate = 0.0;
    int years = 0;

    displayInstructions();
    getUserInput(&principal, &annualRate, &years);
    
    float monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    printf("\nMonthly Payment: %.2f\n", monthlyPayment);
    printSchedule(principal, annualRate, years);

    return 0;
}