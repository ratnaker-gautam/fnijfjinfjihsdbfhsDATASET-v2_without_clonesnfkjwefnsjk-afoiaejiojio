//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MONTHS_PER_YEAR 12
#define WEEKS_PER_MONTH 4

int main() {
    double loan_amount, interest_rate, monthly_payment, total_interest, total_payment;
    int num_years, num_months, num_weeks, num_days;
    time_t start_time, end_time;
    struct tm *start_tm, *end_tm;

    printf("Enter loan amount: ");
    scanf("%lf", &loan_amount);

    printf("Enter interest rate (in percentage): ");
    scanf("%lf", &interest_rate);

    printf("Enter number of years: ");
    scanf("%d", &num_years);

    num_months = num_years * MONTHS_PER_YEAR;
    num_weeks = num_months * WEEKS_PER_MONTH;
    num_days = num_months * 30.4;

    time(&start_time);
    start_tm = localtime(&start_time);

    monthly_payment = loan_amount * pow((1 + interest_rate / 1200), 1200) / (pow(1 + interest_rate / 1200, 1200) - 1);
    total_interest = monthly_payment * num_months - loan_amount;
    total_payment = monthly_payment * num_months;

    printf("Monthly payment: $%.2lf\n", monthly_payment);
    printf("Total interest paid: $%.2lf\n", total_interest);
    printf("Total payment: $%.2lf\n", total_payment);

    time(&end_time);
    end_tm = localtime(&end_time);

    printf("Time taken for mortgage: %d years, %d months, %d weeks, %d days\n",
        end_tm->tm_year - start_tm->tm_year,
        end_tm->tm_mon - start_tm->tm_mon,
        end_tm->tm_mday - start_tm->tm_mday,
        end_tm->tm_hour - start_tm->tm_hour
    );

    return 0;
}