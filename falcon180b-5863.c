//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: systematic
#include <stdio.h>
#include <math.h>

#define PI 3.14159

int main() {
    double principal, rate, time, payment;
    int choice;
    char ch;
    
    do {
        printf("\n\nWelcome to the Mortgage Calculator\n\n");
        printf("Enter 1 to Calculate Monthly Payment\n");
        printf("Enter 2 to Calculate Total Interest\n");
        printf("Enter 3 to Calculate Total Cost\n");
        printf("Enter 4 to Exit\n");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("\nEnter Principal Amount: ");
                scanf("%lf", &principal);
                printf("Enter Interest Rate: ");
                scanf("%lf", &rate);
                printf("Enter Time Period (in years): ");
                scanf("%lf", &time);
                
                payment = principal * rate * pow(1 + rate, time) / 
                            (1 - pow(1 + rate, time));
                
                printf("\nMonthly Payment: $%.2lf\n", payment);
                break;
                
            case 2:
                printf("\nEnter Principal Amount: ");
                scanf("%lf", &principal);
                printf("Enter Interest Rate: ");
                scanf("%lf", &rate);
                printf("Enter Time Period (in years): ");
                scanf("%lf", &time);
                
                payment = principal * rate * pow(1 + rate, time) / 
                            (1 - pow(1 + rate, time));
                
                double total_interest = (payment * time) - principal;
                
                printf("\nTotal Interest: $%.2lf\n", total_interest);
                break;
                
            case 3:
                printf("\nEnter Principal Amount: ");
                scanf("%lf", &principal);
                printf("Enter Interest Rate: ");
                scanf("%lf", &rate);
                printf("Enter Time Period (in years): ");
                scanf("%lf", &time);
                
                payment = principal * rate * pow(1 + rate, time) / 
                            (1 - pow(1 + rate, time));
                
                double total_cost = (payment * time) - principal;
                
                printf("\nTotal Cost: $%.2lf\n", total_cost);
                break;
                
            case 4:
                printf("\nExiting...\n");
                break;
                
            default:
                printf("\nInvalid Choice! Try Again...\n");
        }
        
        printf("\nDo you want to continue? (y/n): ");
        scanf(" %c", &ch);
        
    } while(ch == 'y' || ch == 'Y');
    
    return 0;
}