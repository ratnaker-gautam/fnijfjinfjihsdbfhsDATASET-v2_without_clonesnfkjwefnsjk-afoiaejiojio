//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: medieval
#include <stdio.h>
#include <math.h>

void displayWelcome() {
    printf("========================================\n");
    printf("   Welcome to the Kingdom's Mortgage\n");
    printf("        Calculator of Yore\n");
    printf("========================================\n");
}

void displayFarewell() {
    printf("========================================\n");
    printf("   Thank you for using our services!\n");
    printf("         May your coffers overflow!\n");
    printf("========================================\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int numberOfPayments = years * 12;
    
    double monthlyPayment = (principal * monthlyInterestRate) /
                            (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return monthlyPayment;
}

void displayAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double balance = principal;
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    
    printf("\nAmortization Schedule:\n");
    printf("-------------------------------------------------------\n");
    printf(" Month | Payment | Principal | Interest | Remaining Balance\n");
    printf("-------------------------------------------------------\n");
    
    for (int month = 1; month <= years * 12; month++) {
        double interest = balance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interest;
        balance -= principalPayment;

        printf("%5d | %.2f | %.2f | %.2f | %.2f\n", 
               month, monthlyPayment, principalPayment, interest, balance);
    }
    
    printf("-------------------------------------------------------\n");
}

int main() {
    displayWelcome();
    
    double principal;
    double annualInterestRate;
    int years;

    printf("Pray tell, what sum dost thou wish to borrow (in gold coins)?\n");
    scanf("%lf", &principal);

    printf("What is the annual interest rate (in percentage)?\n");
    scanf("%lf", &annualInterestRate);

    printf("Over how many years dost thou wish to repay the loan?\n");
    scanf("%d", &years);

    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    printf("\n========================================\n");
    printf("Thy Monthly Payment shall be: %.2f gold coins\n", monthlyPayment);
    printf("========================================\n");

    displayAmortizationSchedule(principal, annualInterestRate, years);
    
    displayFarewell();
    return 0;
}