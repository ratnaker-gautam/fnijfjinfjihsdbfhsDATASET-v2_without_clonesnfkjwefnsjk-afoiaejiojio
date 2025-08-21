//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: decentralized
#include <stdio.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interest, int term){
    double monthlyRate = interest / 1200; // Convert interest to monthly rate
    double payment = principal * monthlyRate * pow((1 + monthlyRate), term) / (pow((1 + monthlyRate), term) - 1);
    return payment;
}

// Function to print amortization schedule
void printAmortizationSchedule(double principal, double interest, int term){
    double monthlyPayment = calculateMonthlyPayment(principal, interest, term);
    double balance = principal;
    int year = 1;
    int month = 1;

    while(balance > 0){
        double interestAmount = balance * interest / 1200; // Calculate monthly interest
        double principalAmount = monthlyPayment - interestAmount; // Calculate monthly principal
        balance -= principalAmount; // Update balance

        printf("Year %d, Month %d\n", year, month);
        printf("Balance: $%.2f\n", balance);
        printf("Monthly Payment: $%.2f\n", monthlyPayment);
        printf("Interest: $%.2f\n", interestAmount);
        printf("Principal: $%.2f\n\n", principalAmount);

        month++;
        if(month == 13){
            year++;
            month = 1;
        }
    }
}

// Main function to get user input and call other functions
int main(){
    double principal;
    double interest;
    int term;

    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &interest);

    printf("Enter loan term (in years): ");
    scanf("%d", &term);

    printf("Monthly Payment: $%.2f\n", calculateMonthlyPayment(principal, interest, term));
    printAmortizationSchedule(principal, interest, term);

    return 0;
}