//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Defining a structure for a Mortgage
struct Mortgage {
    double principal;
    double interest_rate;
    int years;
};

// Function to calculate monthly payment
double calculate_monthly_payment(struct Mortgage mortgage) {
    double monthly_rate = mortgage.interest_rate / 100 / 12;
    int number_of_payments = mortgage.years * 12;
    double monthly_payment;

    // Using the formula for monthly payment calculation
    monthly_payment = (mortgage.principal * monthly_rate) / (1 - pow(1 + monthly_rate, -number_of_payments));
    
    return monthly_payment;
}

// Function to display a menu
void display_menu() {
    printf("**********************************\n");
    printf("*       Post-Apocalyptic Mortgage\n");
    printf("*    Survivor's Mortgage Calculator\n");
    printf("**********************************\n");
    printf("1. Calculate a new mortgage\n");
    printf("2. Exit\n");
}

// Function to get user input
struct Mortgage get_input() {
    struct Mortgage mortgage;
    
    printf("Enter the principal amount (in scavenged credits): ");
    scanf("%lf", &mortgage.principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &mortgage.interest_rate);
    
    printf("Enter the number of years (in this dangerous world): ");
    scanf("%d", &mortgage.years);
    
    return mortgage;
}

// Main function
int main() {
    int choice;
    struct Mortgage mortgage;
    double monthly_payment;

    do {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                mortgage = get_input();
                monthly_payment = calculate_monthly_payment(mortgage);
                printf("Your monthly payment for this mortgage is: %.2lf scavenged credits\n", monthly_payment);
                break;
            case 2:
                printf("Flee the horrors of the wasteland. Good luck, survivor!\n");
                break;
            default:
                printf("Invalid choice. Try avoiding the mutant raiders and make a better choice!\n");
        }
    } while (choice != 2);

    return 0;
}

/* Note to survivors: This program is meant to help you find your way through the finance madness amidst ruins! 
   Be cautious while dealing with your finances, for the wasteland is as unpredictable as interest rates! 
   May the odds be in your favor as you rebuild civilization from the ashes! */