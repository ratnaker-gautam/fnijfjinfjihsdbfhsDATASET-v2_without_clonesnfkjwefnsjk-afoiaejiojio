//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: expert-level
#include <stdio.h>
#include <math.h>

//Function to check if input is a valid number
int isValidNumber(double num){
    if(num <= 0){
        printf("Invalid input. Please enter a positive number.\n");
        return 0;
    }
    else{
        return 1;
    }
}

//Function to calculate monthly payment
double calculateMonthlyPayment(double loanAmount, double interestRate, int loanTerm){
    double monthlyInterestRate = interestRate / 12;
    int numberOfPayments = loanTerm * 12;
    double monthlyPayment = (loanAmount * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return monthlyPayment;
}

//Function to calculate total interest paid
double calculateTotalInterest(double loanAmount, double interestRate, int loanTerm){
    double monthlyInterestRate = interestRate / 12;
    int numberOfPayments = loanTerm * 12;
    double monthlyPayment = (loanAmount * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    double totalInterest = (monthlyPayment * numberOfPayments) - loanAmount;
    return totalInterest;
}

int main(){
    double loanAmount, interestRate, monthlyPayment, totalInterest;

    //Get loan amount from user
    printf("Enter the loan amount: ");
    if(!scanf("%lf", &loanAmount)){
        printf("Invalid input. Please enter a number.\n");
        return 0;
    }

    //Get interest rate from user
    printf("Enter the interest rate (%): ");
    if(!scanf("%lf", &interestRate)){
        printf("Invalid input. Please enter a number.\n");
        return 0;
    }

    //Get loan term from user
    int loanTerm;
    printf("Enter the loan term (in years): ");
    if(!scanf("%d", &loanTerm)){
        printf("Invalid input. Please enter a number.\n");
        return 0;
    }

    //Calculate monthly payment and total interest
    monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, loanTerm);
    totalInterest = calculateTotalInterest(loanAmount, interestRate, loanTerm);

    //Display results
    printf("Monthly payment: $%.2lf\n", monthlyPayment);
    printf("Total interest paid: $%.2lf\n", totalInterest);

    return 0;
}