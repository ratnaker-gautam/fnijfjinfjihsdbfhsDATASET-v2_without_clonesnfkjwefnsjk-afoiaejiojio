//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

//function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interest, int years) {
    double payment = (principal * interest) / (1 - pow(1 + interest, -years * 12));
    return payment;
}

//function to calculate total payment
double calculateTotalPayment(double monthlyPayment, int years) {
    double totalPayment = monthlyPayment * (years * 12);
    return totalPayment;
}

//function to calculate total interest
double calculateTotalInterest(double principal, double monthlyPayment, int years) {
    double totalPayment = calculateTotalPayment(monthlyPayment, years);
    double totalInterest = totalPayment - principal;
    return totalInterest;
}

int main() {
    double principal, interest, monthlyPayment, totalPayment, totalInterest;
    int years;

    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &interest);

    printf("Enter number of years: ");
    scanf("%d", &years);

    //calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(principal, interest, years);

    //calculate total payment
    totalPayment = calculateTotalPayment(monthlyPayment, years);

    //calculate total interest
    totalInterest = calculateTotalInterest(principal, monthlyPayment, years);

    printf("Monthly payment: $%.2f\n", monthlyPayment);
    printf("Total payment: $%.2f\n", totalPayment);
    printf("Total interest: $%.2f\n", totalInterest);

    return 0;
}