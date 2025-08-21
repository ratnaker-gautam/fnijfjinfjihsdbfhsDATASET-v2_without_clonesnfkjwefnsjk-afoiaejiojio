//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: authentic
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
//Structure declaration for mortgage details
typedef struct{
    float principal;
    float annualInterestRate;
    int termInYears;
    int numPayments;
    float monthlyInterestRate;
    float monthlyPayment;
    float totalPayment;
} mortgage;
//Function declaration for calculating monthly mortgage payment
float calculateMonthlyPayment(mortgage mortgageDetails);
//Function declaration for calculating total mortgage payment
float calculateTotalMortgagePayment(mortgage mortgageDetails);
//Function declaration for setting mortgage details
void setMortgageDetails(mortgage *mortgageDetails);
//Function declaration for displaying mortgage details
void displayMortgageDetails(mortgage mortgageDetails);
int main(void)
{
    //Creating an instance of mortgage structure
    mortgage mortgageDetails;
    //Setting mortgage details
    setMortgageDetails(&mortgageDetails);
    //Calculating monthly mortgage payment
    mortgageDetails.monthlyPayment = calculateMonthlyPayment(mortgageDetails);
    //Calculating total mortgage payment
    mortgageDetails.totalPayment = calculateTotalMortgagePayment(mortgageDetails);
    //Displaying mortgage details
    displayMortgageDetails(mortgageDetails);
    return 0;
}
//Function to set mortgage details
void setMortgageDetails(mortgage *mortgageDetails)
{
    printf("Enter Principal Amount: ");
    scanf("%f",&(*mortgageDetails).principal);
    printf("Enter Annual Interest Rate: ");
    scanf("%f",&(*mortgageDetails).annualInterestRate);
    printf("Enter Term in Years: ");
    scanf("%d",&(*mortgageDetails).termInYears);
    //Calculating numPayments
    (*mortgageDetails).numPayments = (*mortgageDetails).termInYears * 12;
    //Calculating monthlyInterestRate
    (*mortgageDetails).monthlyInterestRate = (*mortgageDetails).annualInterestRate / 1200;
    printf("\nMortgage Details Entered Successfully.\n");
}
//Function to calculate monthly mortgage payment
float calculateMonthlyPayment(mortgage mortgageDetails)
{
    float monthlyPayment = (mortgageDetails.principal * mortgageDetails.monthlyInterestRate) / (1 - pow(1 + mortgageDetails.monthlyInterestRate, -mortgageDetails.numPayments));
    return monthlyPayment;
}
//Function to calculate total mortgage payment
float calculateTotalMortgagePayment(mortgage mortgageDetails)
{
    float totalPayment = mortgageDetails.principal + mortgageDetails.monthlyPayment * (mortgageDetails.numPayments - 1);
    return totalPayment;
}
//Function to display mortgage details
void displayMortgageDetails(mortgage mortgageDetails)
{
    printf("\nMortgage Details:\n");
    printf("Principal Amount: %.2f\n", mortgageDetails.principal);
    printf("Annual Interest Rate: %.2f%%\n", mortgageDetails.annualInterestRate * 100);
    printf("Term in Years: %d\n", mortgageDetails.termInYears);
    printf("Number of Payments: %d\n", mortgageDetails.numPayments);
    printf("Monthly Interest Rate: %.6f%%\n", mortgageDetails.monthlyInterestRate * 100);
    printf("Monthly Payment: %.2f\n", mortgageDetails.monthlyPayment);
    printf("Total Payment: %.2f\n", mortgageDetails.totalPayment);
}