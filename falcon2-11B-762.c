//Falcon2-11B DATASET v1.0 Category: Mortgage Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_NUM_MONTHS 360
#define MAX_NUM_YEARS 30
#define MAX_AMOUNT_PAYMENT 99999.99

typedef struct {
    double annualInterestRate;
    double totalAmountPaid;
    double totalAmountPaidFixed;
    double totalInterestPaid;
    double totalInterestPaidFixed;
    double totalPayment;
    double totalPaymentFixed;
    double remainingBalance;
    double remainingBalanceFixed;
    double remainingBalanceFixed_n;
    double totalNumberOfPayments;
    double totalNumberOfPaymentsFixed;
} mortgage;

double get_monthly_interest_rate(double annualInterestRate) {
    return annualInterestRate / 100 / 12;
}

double get_fixed_monthly_payment(double totalAmountPaid, double monthlyInterestRate) {
    return totalAmountPaid / 12 / (1 + monthlyInterestRate);
}

double get_variable_monthly_payment(double remainingBalance, double monthlyInterestRate) {
    return remainingBalance * (monthlyInterestRate + get_monthly_interest_rate(monthlyInterestRate));
}

void display_mortgage(mortgage* mortgage) {
    printf("Annual Interest Rate: %.2f%%\n", mortgage->annualInterestRate);
    printf("Total Amount Paid: $%.2f\n", mortgage->totalAmountPaid);
    printf("Total Interest Paid: $%.2f\n", mortgage->totalInterestPaid);
    printf("Total Number of Payments: %ld\n", mortgage->totalNumberOfPayments);
    printf("Remaining Balance: $%.2f\n", mortgage->remainingBalance);
}

int main() {
    mortgage mortgage_info;

    srand(time(NULL)); // initialize random number generator

    mortgage_info.annualInterestRate = 5.0;
    mortgage_info.totalAmountPaid = 50000.00;
    mortgage_info.totalInterestPaid = 0.00;
    mortgage_info.totalNumberOfPayments = 0;

    for (int i = 0; i < MAX_NUM_MONTHS; i++) {
        mortgage_info.totalInterestPaid += get_monthly_interest_rate(mortgage_info.annualInterestRate) * mortgage_info.totalAmountPaid / 12;
        mortgage_info.totalAmountPaid += get_fixed_monthly_payment(mortgage_info.totalAmountPaid, mortgage_info.annualInterestRate / 100 / 12);
        mortgage_info.totalNumberOfPayments++;
    }

    display_mortgage(&mortgage_info);

    return 0;
}