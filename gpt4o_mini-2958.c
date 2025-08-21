//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Cryptic
#include <stdio.h>
#include <math.h>

float calcMonthlyPayment(float principal, float annualRate, int years) {
    float monthlyRate = annualRate / 100 / 12;
    int months = years * 12;
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -months));
}

void displayAmortizationSchedule(float principal, float annualRate, int years) {
    float monthlyPayment = calcMonthlyPayment(principal, annualRate, years);
    float remainingBalance = principal;
    float monthlyRate = annualRate / 100 / 12;
    int months = years * 12;

    printf("\nAmortization Schedule:\n");
    printf("Payment#\tPayment\t\tPrincipal\tInterest\tBalance\n");

    for (int i = 1; i <= months; i++) {
        float interest = remainingBalance * monthlyRate;
        float principalPayment = monthlyPayment - interest;
        remainingBalance -= principalPayment;

        printf("%3d\t\t%.2f\t%.2f\t%.2f\t%.2f\n", i,
            monthlyPayment, principalPayment, interest, remainingBalance);
    }
}

int main() {
    float principal = 0.0f, annualRate = 0.0f;
    int years = 0;

    printf("Enter Principal Amount (in dollars): ");
    scanf("%f", &principal);
    if (principal <= 0) {
        printf("Principal must be positive!\n");
        return 1;
    }

    printf("Enter Annual Interest Rate (in percentage): ");
    scanf("%f", &annualRate);
    if (annualRate <= 0) {
        printf("Interest rate must be positive!\n");
        return 1;
    }

    printf("Enter Term (in years): ");
    scanf("%d", &years);
    if (years <= 0) {
        printf("Term must be a positive number!\n");
        return 1;
    }

    float monthlyPayment = calcMonthlyPayment(principal, annualRate, years);
    printf("\nMonthly Payment: %.2f\n", monthlyPayment);
    
    displayAmortizationSchedule(principal, annualRate, years);

    return 0;
}