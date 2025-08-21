//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <inttypes.h>

typedef struct Complex {
    int32_t real;
    int32_t imag;
} complex;

void print_complex(complex z) {
    printf("(%.0f, %.0f)i\n", z.real, z.imag);
}

complex add_complex(complex a, complex b) {
    complex sum;
    sum.real = a.real + b.real;
    sum.imag = a.imag + b.imag;
    return sum;
}

complex sub_complex(complex a, complex b) {
    complex diff;
    diff.real = a.real - b.real;
    diff.imag = a.imag - b.imag;
    return diff;
}

complex mul_complex(complex a, complex b) {
    complex prod;
    prod.real = a.real * b.real - a.imag * b.imag;
    prod.imag = a.real * b.imag + a.imag * b.real;
    return prod;
}

complex div_complex(complex a, complex b) {
    complex quot;
    quot.real = (a.real * b.real + a.imag * b.imag) / (pow(b.real, 2) + pow(b.imag, 2));
    quot.imag = (a.imag * b.real - a.real * b.imag) / (pow(b.real, 2) + pow(b.imag, 2));
    return quot;
}

complex input_complex() {
    complex num;
    char str[50];
    printf("Enter complex number in the format real+imaginaryi: ");
    scanf("%s", str);
    sscanf(str, "%d%c%d%c", &num.real, &num.imag, NULL, NULL);
    return num;
}

bool is_equal_complex(complex a, complex b) {
    return (a.real == b.real && a.imag == b.imag);
}

void free_complex(complex *num) {
    free(num);
}

int main() {
    complex num1, num2, sum, diff, prod, quot;

    num1 = input_complex();
    num2 = input_complex();

    sum = add_complex(num1, num2);
    printf("Sum: ");
    print_complex(sum);

    diff = sub_complex(num1, num2);
    printf("Difference: ");
    print_complex(diff);

    prod = mul_complex(num1, num2);
    printf("Product: ");
    print_complex(prod);

    quot = div_complex(num1, num2);
    printf("Quotient: ");
    print_complex(quot);

    if (is_equal_complex(num1, num2)) {
        printf("Numbers are equal.\n");
    } else {
        printf("Numbers are not equal.\n");
    }

    free_complex(&num1);
    free_complex(&num2);
    free_complex(&sum);
    free_complex(&diff);
    free_complex(&prod);
    free_complex(&quot);

    return 0;
}