//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Cryptic
#include <stdio.h>
#include <math.h>

#define P 0
#define R 1
#define N 2
#define M 3
#define E 4

typedef struct {
    double m[5]; // Array to hold mortgage variables
} Mortgage;

void calcMortgage(Mortgage *mort, void(*dispFunc)(double)) {
    double p = mort->m[P]; // Principal
    double r = (mort->m[R] / 100) / 12; // Monthly Interest Rate
    double n = mort->m[N]; // Number of payments
    mort->m[M] = (p * r * pow(1 + r, n)) / (pow(1 + r, n) - 1); // Monthly Payment
    dispFunc(mort->m[M]);
}

void display(double val) {
    printf("Monthly Payment: %.2f\n", val);
}

void inputMortgage(Mortgage *mort) {
    printf("Enter Principal Amount: ");
    scanf("%lf", &mort->m[P]);
    printf("Enter Annual Interest Rate (%%): ");
    scanf("%lf", &mort->m[R]);
    printf("Enter Total Number of Payments (Months): ");
    scanf("%lf", &mort->m[N]);
}

void hideInput() {
    // Placeholder for future input hiding logic
}

int main() {
    Mortgage mortg;
    char ch;
    while (1) {
        printf("\nMortgage Calculator\n");
        printf("1. Compute Monthly Payment\n");
        printf("2. Exit\n");
        printf("Choose an option (1-2): ");
        ch = getchar();
        getchar(); // clear the newline character

        switch (ch) {
            case '1':
                inputMortgage(&mortg);
                calcMortgage(&mortg, display);
                break;
            case '2':
                return 0;
            default:
                printf("Invalid Option! Try Again.\n");
        }
    }
    return 0;
}