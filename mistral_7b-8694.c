//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int n;
    int k;
} BinomialCoefficientInput;

double shannon_entropy(double p) {
    if (p <= 0 || p >= 1)
        return 0;
    else
        return -p * log2(p) - (1 - p) * log2(1 - p);
}

double calculate_binomial_coefficient_recursive(BinomialCoefficientInput input) {
    if (input.k > input.n || input.k < 0 || input.n < 0)
        return 0;

    if (input.k == 0 || input.n == 0)
        return 1;

    double top = pow(input.n, shannon_entropy(1.0 * (input.n - input.k) / input.n));
    double bottom = pow(input.n, shannon_entropy(1.0 * input.k / input.n));
    double result = top / bottom;

    return result * calculate_binomial_coefficient_recursive((BinomialCoefficientInput) {
        .n = input.n - 1,
        .k = input.k
    });
}

int main() {
    int n, k;

    printf("Enter the value of n: ");
    scanf("%d", &n);
    printf("Enter the value of k: ");
    scanf("%d", &k);

    if (n < 0 || k < 0) {
        printf("Invalid input. n and k should be non-negative integers.\n");
        return 1;
    }

    double binomial_coefficient = calculate_binomial_coefficient_recursive((BinomialCoefficientInput) {
        .n = n,
        .k = k
    });

    printf("Binomial coefficient of %d C %d is %.2lf\n", n, k, binomial_coefficient);

    return 0;
}