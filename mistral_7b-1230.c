//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: single-threaded
#define MONTHS_PER_YEAR 12
#define MIN_YEARS 1
#define MAX_YEARS 30
#define MIN_RATE 1.0
#define MAX_RATE 15.0
#define MIN_LOAN_AMOUNT 10000.0
#define MAX_LOAN_AMOUNT 1000000.0

double calculate_monthly_payment(double loan_amount, double interest_rate, int loan_term_years);

int main(int argc, char **argv) {
    if (argc != 4) {
        printf("Usage: %s <loan_amount> <interest_rate> <loan_term_years>\n", argv[0]);
        return 1;
    }

    double loan_amount = atof(argv[1]);
    double interest_rate = atof(argv[2]);
    int loan_term_years = atoi(argv[3]);

    if (loan_term_years < MIN_YEARS || loan_term_years > MAX_YEARS || loan_amount < MIN_LOAN_AMOUNT || loan_amount > MAX_LOAN_AMOUNT || interest_rate < MIN_RATE || interest_rate > MAX_RATE) {
        printf("Invalid input: loan_amount=%.2f, interest_rate=%.2f, loan_term_years=%d\n", loan_amount, interest_rate, loan_term_years);
        return 1;
    }

    double monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, loan_term_years);

    printf("Monthly payment: %.2f\n", monthly_payment / MONTHS_PER_YEAR);

    return 0;
}

double calculate_monthly_payment(double loan_amount, double interest_rate, int loan_term_years) {
    // Calculate monthly payment here
    // Use the formula: M = P[i(1 + i)^n]/[(1 + i)^n – 1]
    // where:
    // M = Monthly payment
    // P = Principal loan amount
    // i = Monthly interest rate (annual rate divided by 12)
    // n = Number of monthly payments (loan term in years multiplied by 12)

    double monthly_interest_rate = interest_rate / MONTHS_PER_YEAR;
    int number_of_payments = loan_term_years * MONTHS_PER_YEAR;

    double top = pow(1 + monthly_interest_rate, number_of_payments);
    double bottom = pow(1 + monthly_interest_rate, number_of_payments) - 1;

    double monthly_payment = loan_amount * monthly_interest_rate * top / bottom;

    return monthly_payment;
}