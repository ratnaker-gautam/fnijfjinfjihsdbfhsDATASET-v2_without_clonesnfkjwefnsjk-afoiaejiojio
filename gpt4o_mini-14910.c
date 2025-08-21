//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: cheerful
#include <stdio.h>
#include <math.h>

// Function prototypes
void printGreeting();
void getLoanParameters(double *principal, double *annualRate, int *years);
double calculateMonthlyPayment(double principal, double monthlyRate, int totalPayments);
void printResults(double monthlyPayment, int totalPayments);

int main() {
    double principal = 0.0;               // Total loan amount
    double annualRate = 0.0;              // Annual interest rate
    int years = 0;                         // Years to pay off
    double monthlyRate = 0.0;              // Monthly interest rate
    int totalPayments = 0;                 // Total number of payments

    // Display a cheerful greeting
    printGreeting();
    
    // Get loan parameters from the user
    getLoanParameters(&principal, &annualRate, &years);

    // Calculate monthly variables
    monthlyRate = annualRate / 100 / 12;  // Convert annual rate to monthly
    totalPayments = years * 12;            // Total number of monthly payments

    // Calculate the monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, monthlyRate, totalPayments);
    
    // Display the results to the user
    printResults(monthlyPayment, totalPayments);
    
    return 0;
}

// Function to greet the user
void printGreeting() {
    printf("🎉 Welcome to the Mortgage Calculator! 🎉\n");
    printf("Let's make your home-buying journey a little brighter! 🌞\n");
}

// Function to gather loan details from the user
void getLoanParameters(double *principal, double *annualRate, int *years) {
    printf("Please enter the total loan amount (Principal): $");
    scanf("%lf", principal);
    
    printf("What's the annual interest rate? (as a percentage): ");
    scanf("%lf", annualRate);
    
    printf("For how many years do you want to take this loan?: ");
    scanf("%d", years);
    
    // Input validations
    if (*principal <= 0 || *annualRate < 0 || *years <= 0) {
        printf("Oops! It looks like you've entered some details incorrectly. Let's try this again! 🙈\n");
        getLoanParameters(principal, annualRate, years); // Recursion to try again
    }
}

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double monthlyRate, int totalPayments) {
    if (monthlyRate == 0) {
        return principal / totalPayments; // If interest rate is 0%
    } else {
        return principal * (monthlyRate * pow(1 + monthlyRate, totalPayments)) / 
               (pow(1 + monthlyRate, totalPayments) - 1);
    }
}

// Function to print the results
void printResults(double monthlyPayment, int totalPayments) {
    printf("\n🎈 Congratulations! 🎈\n");
    printf("Your estimated monthly mortgage payment will be: $%.2f\n", monthlyPayment);
    printf("You will make a total of %d payments over the life of the loan. 🎶\n", totalPayments);
    printf("Now you are one step closer to owning your dream home! 🏡💖\n");
}