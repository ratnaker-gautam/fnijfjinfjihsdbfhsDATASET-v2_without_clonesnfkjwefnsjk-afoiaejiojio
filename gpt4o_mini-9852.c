//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: systematic
#include <stdio.h>
#include <math.h>

void display_menu();
void calculate_monthly_payment();
void calculate_total_payment();
void calculate_total_interest();

int main() {
    int choice;
    
    do {
        display_menu();
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                calculate_monthly_payment();
                break;
            case 2:
                calculate_total_payment();
                break;
            case 3:
                calculate_total_interest();
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        
    } while (choice != 4);
    
    return 0;
}

void display_menu() {
    printf("\n---------- Mortgage Calculator ----------\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Calculate Total Payment\n");
    printf("3. Calculate Total Interest\n");
    printf("4. Exit\n");
    printf("-----------------------------------------\n");
}

void calculate_monthly_payment() {
    double principal, annual_rate, monthly_rate;
    int num_payments;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annual_rate);
    
    printf("Enter the number of payments (months): ");
    scanf("%d", &num_payments);
    
    monthly_rate = (annual_rate / 100) / 12;
    
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_payments));
    
    printf("Your Monthly Payment is: %.2lf\n", monthly_payment);
}

void calculate_total_payment() {
    double principal, annual_rate;
    int num_payments;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annual_rate);
    
    printf("Enter the number of payments (months): ");
    scanf("%d", &num_payments);
    
    double monthly_payment = (principal * (annual_rate / 100 / 12)) / (1 - pow(1 + (annual_rate / 100 / 12), -num_payments));
    
    double total_payment = monthly_payment * num_payments;
    
    printf("Your Total Payment over the loan period is: %.2lf\n", total_payment);
}

void calculate_total_interest() {
    double principal, annual_rate;
    int num_payments;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annual_rate);
    
    printf("Enter the number of payments (months): ");
    scanf("%d", &num_payments);
    
    double monthly_payment = (principal * (annual_rate / 100 / 12)) / (1 - pow(1 + (annual_rate / 100 / 12), -num_payments));
    
    double total_payment = monthly_payment * num_payments;
    double total_interest = total_payment - principal;
    
    printf("Your Total Interest paid over the loan period is: %.2lf\n", total_interest);
}