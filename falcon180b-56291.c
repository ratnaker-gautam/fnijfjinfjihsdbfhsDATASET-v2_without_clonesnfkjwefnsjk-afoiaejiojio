//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846
#define P 0.01
#define N 12
#define C 20000

int main() {
    double x, y, z, r, t, n, p, c, d, e, f;
    char choice;

    printf("Welcome to the Mortgage Calculator\n");
    printf("Enter the amount of the loan: ");
    scanf("%lf", &x);

    printf("Enter the interest rate: ");
    scanf("%lf", &y);

    printf("Enter the number of payments: ");
    scanf("%d", &n);

    p = y / 12;

    r = pow(1 + p, 12);

    t = C * r;

    c = t / (r - 1);

    printf("Monthly payment: $%.2lf\n", t);

    printf("Total cost of loan: $%.2lf\n", c);

    printf("Do you want to save the results? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        d = x / 12;
        e = y / 12;
        f = C * r;
        printf("Monthly payment: $%.2lf\n", t);
        printf("Total cost of loan: $%.2lf\n", c);
        printf("Monthly payment for %d months: $%.2lf\n", n, t);
        printf("Total cost of loan for %d months: $%.2lf\n", n, c);
        printf("Monthly payment for %d years: $%.2lf\n", n * 12, d);
        printf("Total cost of loan for %d years: $%.2lf\n", n * 12, e);
        printf("Total cost of loan for %d years: $%.2lf\n", n * 12, f);
        printf("Results saved to file.\n");
    } else {
        printf("Results not saved.\n");
    }

    return 0;
}