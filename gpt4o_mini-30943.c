//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: future-proof
#include <stdio.h>
#include <math.h>

#define MAX_LOANS 10

typedef struct {
    double principal;
    double annualRate;
    int years;
} Mortgage;

void calculateMonthlyPayment(Mortgage mortgage, double *payment) {
    double monthlyRate = mortgage.annualRate / 100 / 12;
    int totalPayments = mortgage.years * 12;

    if (monthlyRate == 0) {
        *payment = mortgage.principal / totalPayments;
    } else {
        *payment = (mortgage.principal * monthlyRate) /
                   (1 - pow(1 + monthlyRate, -totalPayments));
    }
}

void displayAmortizationSchedule(Mortgage mortgage) {
    double monthlyRate = mortgage.annualRate / 100 / 12;
    double monthlyPayment = 0;
    calculateMonthlyPayment(mortgage, &monthlyPayment);

    printf("\nAmortization Schedule for %.2f mortgage at %.2f%% interest over %d years\n",
           mortgage.principal, mortgage.annualRate, mortgage.years);
    printf("Payment Number\tPayment\t\tInterest\tPrincipal\tRemaining Balance\n");

    double balance = mortgage.principal;
    for (int i = 1; i <= mortgage.years * 12; i++) {
        double interest = balance * monthlyRate;
        double principal = monthlyPayment - interest;
        balance -= principal;

        printf("%d\t\t%.2f\t%.2f\t%.2f\t%.2f\n", 
               i, monthlyPayment, interest, principal, balance < 0 ? 0 : balance);
    }
}

void displayInstructions() {
    printf("Welcome to the Mortgage Calculator!\n\n");
    printf("Please enter the following details:\n");
    printf("1. Principal Amount: (e.g., 200000)\n");
    printf("2. Annual Interest Rate: (e.g., 5.0 for 5%%)\n");
    printf("3. Loan Term in Years: (e.g., 30 for 30 years)\n");
}

int main() {
    Mortgage mortgages[MAX_LOANS];
    int loanCount = 0;

    while (loanCount < MAX_LOANS) {
        displayInstructions();
        int loanNumber = loanCount + 1;
        printf("Loan %d:\n", loanNumber);

        printf("Enter Principal Amount: ");
        scanf("%lf", &mortgages[loanCount].principal);
        printf("Enter Annual Interest Rate: ");
        scanf("%lf", &mortgages[loanCount].annualRate);
        printf("Enter Loan Term in Years: ");
        scanf("%d", &mortgages[loanCount].years);

        displayAmortizationSchedule(mortgages[loanCount]);
        loanCount++;

        char more;
        if (loanCount < MAX_LOANS) {
            printf("Would you like to calculate another mortgage? (y/n): ");
            scanf(" %c", &more);
            if (more != 'y') {
                break;
            }
        }
    }

    printf("Thank you for using the Mortgage Calculator! Goodbye!\n");
    return 0;
}