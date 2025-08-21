//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: romantic
#include <stdio.h>
#include <math.h>

// In the garden of life, where love blossoms,
// A mortgage calculator serves as our vessel,
// To foster dreams, to build a home,
 
int main() {
    double principal, annualRate, monthlyRate, termYears, termMonths, monthlyPayment;
    
    // Like the sun and moon entwined,
    printf("Welcome to the Mortgage Calculator, dear heart.\n\n");
   
    // Speak your heart's desire, the principal amount,
    printf("Enter the loan amount (principal): ");
    scanf("%lf", &principal);
    
    // The passion we feel for lower rates,
    printf("Enter the annual interest rate (in percent): ");
    scanf("%lf", &annualRate);
    
    // Turning years into sweet memories,
    printf("Enter the term of the loan in years: ");
    scanf("%lf", &termYears);
    
    // Convert annual rate to monthly rate,
    monthlyRate = (annualRate / 100) / 12;
    
    // Converting years into months,
    termMonths = termYears * 12;
    
    // When passion ignites, let's calculate the monthly payment,
    monthlyPayment = principal * (monthlyRate * pow(1 + monthlyRate, termMonths)) / 
                      (pow(1 + monthlyRate, termMonths) - 1);
    
    // And here, in the twilight hour, we unveil the truth,
    printf("\nYour monthly mortgage payment is: $%.2f\n", monthlyPayment);
    
    // In the garden of love, let’s look at the total cost,
    double totalCost = monthlyPayment * termMonths;
    printf("Over the term of %.2f years, you will pay a total of: $%.2f\n", termYears, totalCost);
    
    // And amidst the starlit sky, we shall ponder upon the interest.
    double totalInterest = totalCost - principal;
    printf("Thus, the total interest paid will be: $%.2f\n", totalInterest);
    
    // As we conclude this romantic rendezvous,
    printf("\nMay your dreams build a castle of love and happiness!\n");
    
    // Let us cherish our moments of togetherness,
    return 0;
}