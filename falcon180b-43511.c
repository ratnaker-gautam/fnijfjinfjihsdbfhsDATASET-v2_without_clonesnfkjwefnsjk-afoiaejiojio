//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: introspective
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>

// Define the maximum length of the string
#define MAX_LENGTH 100

// Function to validate the input string
int validateInput(char *input) {
    int i;
    for(i=0; input[i]!='\0'; i++) {
        // Check if the input string contains only numbers and decimal point
        if(input[i]<'0' || input[i]>'9' && input[i]!='.') {
            return 0;
        }
    }
    return 1;
}

// Function to calculate the mortgage payment
double calculateMortgagePayment(double principal, double interestRate, int numYears, double downPayment) {
    int i;
    double monthlyInterestRate;
    double monthlyPayment;

    // Calculate the monthly interest rate
    monthlyInterestRate = interestRate/1200;

    // Calculate the monthly payment
    monthlyPayment = (principal*(monthlyInterestRate*pow(1+monthlyInterestRate,numYears)))/(pow(1+monthlyInterestRate,numYears)-1);

    // Subtract the down payment from the principal
    principal -= downPayment;

    // Calculate the mortgage payment
    if(principal <= 0) {
        return 0;
    } else {
        return monthlyPayment;
    }
}

// Function to display the mortgage payment
void displayMortgagePayment(double mortgagePayment) {
    printf("The mortgage payment is: $%.2f\n", mortgagePayment);
}

int main() {
    char input[MAX_LENGTH];
    double principal;
    double interestRate;
    int numYears;
    double downPayment;

    // Initialize the variables
    principal = 0;
    interestRate = 0;
    numYears = 0;
    downPayment = 0;

    // Get the input from the user
    printf("Enter the principal amount: ");
    fgets(input, MAX_LENGTH, stdin);
    sscanf(input, "%lf", &principal);

    printf("Enter the interest rate: ");
    fgets(input, MAX_LENGTH, stdin);
    sscanf(input, "%lf", &interestRate);

    printf("Enter the number of years: ");
    fgets(input, MAX_LENGTH, stdin);
    sscanf(input, "%d", &numYears);

    printf("Enter the down payment: ");
    fgets(input, MAX_LENGTH, stdin);
    sscanf(input, "%lf", &downPayment);

    // Validate the input
    if(validateInput(input)) {
        // Calculate the mortgage payment
        double mortgagePayment = calculateMortgagePayment(principal, interestRate, numYears, downPayment);

        // Display the mortgage payment
        if(mortgagePayment!= 0) {
            displayMortgagePayment(mortgagePayment);
        }
    } else {
        printf("Invalid input. Please enter only numbers and decimal points.\n");
    }

    return 0;
}