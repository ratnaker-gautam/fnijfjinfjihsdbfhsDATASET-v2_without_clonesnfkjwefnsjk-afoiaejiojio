//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

typedef struct {
    double real;
    double imag;
} complex;

void print_complex(complex num) {
    if (num.imag >= 0) {
        printf("%.2f + %.2fi", num.real, num.imag);
    } else {
        printf("%.2f - %.2fi", num.real, fabs(num.imag));
    }
}

complex add_complex(complex num1, complex num2) {
    complex sum;
    sum.real = num1.real + num2.real;
    sum.imag = num1.imag + num2.imag;
    return sum;
}

complex sub_complex(complex num1, complex num2) {
    complex diff;
    diff.real = num1.real - num2.real;
    diff.imag = num1.imag - num2.imag;
    return diff;
}

complex multiply_complex(complex num1, complex num2) {
    complex prod;
    prod.real = (num1.real * num2.real) - (num1.imag * num2.imag);
    prod.imag = (num1.real * num2.imag) + (num1.imag * num2.real);
    return prod;
}

complex power_complex(complex base, int exponent) {
    complex power;
    double temp;

    if (exponent == 0) {
        power.real = 1;
        power.imag = 0;
        return power;
    }

    power = base;

    for (int i = 1; i < exponent; i++) {
        temp = pow(power.real, 2.0);
        power.real = temp * power.real;
        power.imag = power.imag * 2.0;
    }

    return power;
}

int main() {
    int choice;
    complex num1, num2, result;

    printf("Enter the first complex number (real part and imaginary part): ");
    scanf("%lf%lf", &num1.real, &num1.imag);

    printf("Enter the second complex number (real part and imaginary part): ");
    scanf("%lf%lf", &num2.real, &num2.imag);

    printf("\nChoose an operation (+, -, *, ^): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            result = add_complex(num1, num2);
            break;
        case 2:
            result = sub_complex(num1, num2);
            break;
        case 3:
            result = multiply_complex(num1, num2);
            break;
        case 4:
            result = power_complex(num1, 2);
            break;
        default:
            printf("Invalid operation.\n");
            return 1;
    }

    printf("\nThe result of the operation is: ");
    print_complex(result);

    return 0;
}