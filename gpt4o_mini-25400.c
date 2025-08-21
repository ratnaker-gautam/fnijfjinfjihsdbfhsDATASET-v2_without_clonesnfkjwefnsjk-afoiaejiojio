//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: irregular
#include <stdio.h>
#include <math.h>

void displayIntro() {
    printf("Welcome to the Irregular Mortgage Calculator!\n");
    printf("Let's help you find out your monthly mortgage payment!\n");
    printf("==============================================\n");
}

float calculateMonthlyPayment(float principal, float annualRate, int years) {
    float monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    
    float monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

void getInput(float *principal, float *annualRate, int *years) {
    printf("Please enter the loan amount (principal): ");
    scanf("%f", principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%f", annualRate);
    printf("Input the term of the loan (in years): ");
    scanf("%d", years);
}

void displayPayment(float monthlyPayment) {
    printf("Your monthly payment is: $%.2f\n", monthlyPayment);
}

void displayAmortizationSchedule(float principal, float annualRate, int years) {
    float monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    float balance = principal;
    
    printf("\nAmortization Schedule:\n");
    printf("Payment#    Payment     Principal   Interest    Balance\n");
    printf("-----------------------------------------------------\n");
    
    for (int payment = 1; payment <= numberOfPayments; payment++) {
        float interest = balance * monthlyRate;
        float monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
        float principalPayment = monthlyPayment - interest;
        balance -= principalPayment;

        printf("%-10d $%-10.2f $%-10.2f $%-10.2f $%-10.2f\n",
               payment, monthlyPayment, principalPayment, interest, balance);
    }
}

int main() {
    float principal, annualRate;
    int years;

    displayIntro();
    getInput(&principal, &annualRate, &years);
    
    float monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    displayPayment(monthlyPayment);
    
    displayAmortizationSchedule(principal, annualRate, years);
    
    printf("Thank you for using the Irregular Mortgage Calculator! Bye!\n");
    return 0;
}