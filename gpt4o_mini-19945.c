//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: curious
#include <stdio.h>
#include <math.h>

// Function declarations
void displayInstructions();
double calculateMonthlyPayment(double principal, double annualRate, int years);
void calculateAmortizationSchedule(double principal, double monthlyRate, int numberOfPayments);

int main() {
    double principal, annualRate, monthlyPayment;
    int years;

    displayInstructions();

    printf("\nEnter the principal loan amount: ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (e.g., 5.5 for 5.5%%): ");
    scanf("%lf", &annualRate);

    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    printf("\nYour monthly payment is: %.2lf\n", monthlyPayment);
    printf("\nAmortization Schedule:\n");
    calculateAmortizationSchedule(principal, (annualRate / 100) / 12, years * 12);

    return 0;
}

// Function to display the instructions
void displayInstructions() {
    printf("===========================================\n");
    printf("       Welcome to the Mortgage Calculator!  \n");
    printf("===========================================\n");
    printf("This program will help you calculate your monthly mortgage payments.\n");
    printf("You will also see an amortization schedule that breaks down your payments.\n");
    printf("Please provide the values accurately to get the most precise results.\n");
}

// Function to calculate monthly payment using the formula
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = (annualRate / 100) / 12;
    int numberOfPayments = years * 12;
    
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

// Function to calculate and display the amortization schedule
void calculateAmortizationSchedule(double principal, double monthlyRate, int numberOfPayments) {
    double payment, balance, interest, principalPaid;
    
    payment = principal * monthlyRate / (1 - pow(1 + monthlyRate, -numberOfPayments));
    balance = principal;
    
    printf("Payment No | Payment   | Interest  | Principal | Remaining Balance\n");
    printf("---------------------------------------------------------------\n");

    for (int i = 1; i <= numberOfPayments; ++i) {
        interest = balance * monthlyRate;
        principalPaid = payment - interest;
        balance -= principalPaid;
        
        printf("%-11d | %-9.2lf | %-9.2lf | %-9.2lf | %-9.2lf\n", 
                i, payment, interest, principalPaid, balance);
        
        if (balance < 0) {
            balance = 0;
        }
    }

    printf("---------------------------------------------------------------\n");
    printf("Total Payments Made: %.2lf\n", payment * numberOfPayments);
    printf("Total Interest Paid: %.2lf\n", (payment * numberOfPayments) - principal);
    printf("---------------------------------------------------------------\n");
}