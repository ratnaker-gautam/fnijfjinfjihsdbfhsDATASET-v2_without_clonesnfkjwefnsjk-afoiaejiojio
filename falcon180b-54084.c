//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: decentralized
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define TRUE 1
#define FALSE 0

//Function to check if input is valid
int isValidInput(double input){
    if(input < 0){
        printf("Invalid input. Please enter a positive value.\n");
        return FALSE;
    }
    return TRUE;
}

//Function to calculate mortgage payment
double calculateMortgagePayment(double loanAmount, double interestRate, int loanTerm){
    double payment;
    payment = loanAmount * interestRate / (1 - pow(1 + interestRate, -loanTerm));
    return payment;
}

//Function to calculate total interest paid
double calculateTotalInterestPaid(double loanAmount, double interestRate, int loanTerm){
    double payment = loanAmount * interestRate / (1 - pow(1 + interestRate, -loanTerm));
    double totalInterest = loanAmount * interestRate * loanTerm - loanAmount;
    return totalInterest;
}

//Function to print results
void printResults(double loanAmount, double interestRate, int loanTerm, double payment, double totalInterest){
    printf("Loan amount: $%.2f\n", loanAmount);
    printf("Interest rate: %.2f%%\n", interestRate * 100);
    printf("Loan term: %d years\n", loanTerm);
    printf("Monthly payment: $%.2f\n", payment);
    printf("Total interest paid: $%.2f\n", totalInterest);
}

//Main function
int main(){
    double loanAmount, interestRate, payment, totalInterest;
    int loanTerm;

    //Get user input
    printf("Enter loan amount: ");
    if(!scanf("%lf", &loanAmount) ||!isValidInput(loanAmount)){
        return FALSE;
    }

    printf("Enter interest rate: ");
    if(!scanf("%lf", &interestRate) ||!isValidInput(interestRate)){
        return FALSE;
    }

    printf("Enter loan term (in years): ");
    if(!scanf("%d", &loanTerm) || loanTerm <= 0){
        return FALSE;
    }

    //Calculate mortgage payment and total interest paid
    payment = calculateMortgagePayment(loanAmount, interestRate, loanTerm);
    totalInterest = calculateTotalInterestPaid(loanAmount, interestRate, loanTerm);

    //Print results
    printResults(loanAmount, interestRate, loanTerm, payment, totalInterest);

    return TRUE;
}