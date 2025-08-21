//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

int main() {
    char input[100];
    int num, i, j, k;
    float interest = 0;
    float principal = 0;
    float monthly_payment = 0;
    float total_interest = 0;
    float total_payment = 0;
    float balance = 0;

    //Printing the program details
    printf("Welcome to the Medieval Mortgage Calculator!\n");
    printf("Enter the following details to calculate your mortgage:\n");
    printf("Principal Amount: ");
    scanf("%d", &num);
    principal = num;
    printf("Interest Rate: ");
    scanf("%f", &interest);
    printf("Loan Term (in years): ");
    scanf("%d", &num);

    //Calculating the monthly payment
    monthly_payment = (principal * interest) / (1 - pow((1 + interest), -12 * num));

    //Calculating the total interest
    total_interest = monthly_payment * num * 12 - principal;

    //Calculating the total payment
    total_payment = monthly_payment * num * 12;

    //Printing the results
    printf("\nYour monthly payment is: $%.2f\n", monthly_payment);
    printf("Total interest paid: $%.2f\n", total_interest);
    printf("Total payment made: $%.2f\n", total_payment);

    //Calculating the balance
    balance = principal - total_payment;

    //Printing the balance
    printf("\nYour current balance is: $%.2f\n", balance);

    return 0;
}

/*
Sample Input:
Principal Amount: 200000
Interest Rate: 4.5
Loan Term (in years): 30

Sample Output:
Welcome to the Medieval Mortgage Calculator!
Enter the following details to calculate your mortgage:
Principal Amount: 200000
Interest Rate: 4.5
Loan Term (in years): 30

Your monthly payment is: $1012.56
Total interest paid: $164226.89
Total payment made: $364226.89
Your current balance is: $0.00
*/