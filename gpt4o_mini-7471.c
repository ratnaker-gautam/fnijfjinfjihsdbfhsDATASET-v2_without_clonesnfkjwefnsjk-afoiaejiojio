//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: puzzling
#include <stdio.h>
#include <math.h>

void print_welcome_message() {
    printf("Welcome to the Enigmatic Mortgage Calculator!\n");
    printf("Solve the riddle to uncover your path to home ownership.\n");
    printf("What has keys but can't open locks? (Hint: It's not a locksmith!)\n");
    printf("Now, let's proceed to unlock the mysteries of your mortgage...\n");
}

double calculate_monthly_payment(double principal, double annual_rate, int years) {
    double monthly_rate = annual_rate / 100 / 12;
    int total_payments = years * 12;

    // Here lies the formula, shrouded in numbers and found in unexplored lands.
    double denominator = pow((1 + monthly_rate), total_payments) - 1;
    
    if (denominator == 0) {
        return 0; // Cave of despair: avoid division by zero!
    }

    return (principal * monthly_rate * pow((1 + monthly_rate), total_payments)) / denominator;
}

int main() {
    double principal;
    double annual_rate;
    int years;
    
    print_welcome_message();

    // The threshold has been crossed, what do you seek?
    printf("Enter the loan amount (principal): ");
    while (scanf("%lf", &principal) != 1 || principal <= 0) {
        printf("Beware the traps! Enter a positive number for the principal: ");
        while(getchar() != '\n'); // Clear input buffer
    }

    printf("Enter the annual interest rate (in percentage): ");
    while (scanf("%lf", &annual_rate) != 1 || annual_rate <= 0) {
        printf("The puzzle deepens! Enter a positive interest rate: ");
        while(getchar() != '\n'); // Clear input buffer
    }

    printf("Enter the loan term (in years): ");
    while (scanf("%d", &years) != 1 || years <= 0) {
        printf("Another riddle! Provide a positive integer for loan term: ");
        while(getchar() != '\n'); // Clear input buffer
    }

    // The moment of truth has arrived, let calculations unfold...
    double monthly_payment = calculate_monthly_payment(principal, annual_rate, years);
    
    printf("\nThe puzzle is solved!\n");
    printf("Your monthly payment is: $%.2lf\n", monthly_payment);
    printf("But wait! If you could turn back time, what would you change?\n");

    printf("Would you like to see the total payment over the term of the loan? (yes/no): ");
    char choice[4];
    scanf("%s", choice);
    
    // The choice is your own, but only if you choose wisely...
    if (choice[0] == 'y' || choice[0] == 'Y') {
        double total_payment = monthly_payment * years * 12;
        printf("Over the term of %.0f years, you will pay a total of: $%.2lf\n", (double)years, total_payment);
    } else {
        printf("A wise decision! Sometimes, knowing too much can be perilous...\n");
    }

    printf("The jurisdiction of finance is vast! Seek knowledge to empower yourself.\n");
    printf("Thank you for using the Enigmatic Mortgage Calculator!\n");
    
    return 0;
}