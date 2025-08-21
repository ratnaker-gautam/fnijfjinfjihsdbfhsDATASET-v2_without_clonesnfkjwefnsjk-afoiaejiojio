//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: surrealist
#include <stdio.h>

//Function to calculate monthly payment
float calculateMonthlyPayment(float principal, float interestRate, int numberOfMonths) {
    float monthlyInterestRate = interestRate / 12;
    float monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfMonths));
    return monthlyPayment;
}

//Function to calculate total interest paid
float calculateTotalInterest(float principal, float interestRate, int numberOfMonths) {
    float monthlyInterestRate = interestRate / 12;
    float monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfMonths));
    float totalInterest = (monthlyPayment * numberOfMonths) - principal;
    return totalInterest;
}

//Function to calculate amortization schedule
void calculateAmortizationSchedule(float principal, float interestRate, int numberOfMonths, float monthlyPayment) {
    printf("\nAmortization Schedule:\n");
    printf("Month\tPayment\tPrincipal\tInterest\tBalance\n");
    for(int i = 1; i <= numberOfMonths; i++) {
        float balance = principal - (i - 1) * monthlyPayment;
        float interest = monthlyPayment - (balance / numberOfMonths);
        printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", i, monthlyPayment, balance, interest, balance);
    }
}

int main() {
    float principal, interestRate, monthlyPayment, totalInterest;
    int numberOfMonths;

    //Get user input
    printf("Enter principal amount: ");
    scanf("%f", &principal);
    printf("Enter interest rate: ");
    scanf("%f", &interestRate);
    printf("Enter number of months: ");
    scanf("%d", &numberOfMonths);

    //Calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(principal, interestRate, numberOfMonths);

    //Calculate total interest paid
    totalInterest = calculateTotalInterest(principal, interestRate, numberOfMonths);

    //Print results
    printf("\nResults:\n");
    printf("Monthly Payment: %.2f\n", monthlyPayment);
    printf("Total Interest Paid: %.2f\n", totalInterest);

    //Calculate amortization schedule
    calculateAmortizationSchedule(principal, interestRate, numberOfMonths, monthlyPayment);

    return 0;
}