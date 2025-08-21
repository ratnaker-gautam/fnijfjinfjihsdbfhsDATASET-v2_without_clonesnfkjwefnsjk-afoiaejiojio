//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

typedef struct {
    double a;
    double b;
    double result;
} Complex;

Complex complexAddition(Complex num1, Complex num2) {
    Complex sum;
    sum.a = num1.a + num2.a;
    sum.b = num1.b + num2.b;
    sum.result = sqrt(pow(sum.a, 2) + pow(sum.b, 2));
    return sum;
}

Complex complexMultiplication(Complex num1, Complex num2) {
    Complex product;
    product.a = (num1.a * num2.a) - (num1.b * num2.b);
    product.b = (num1.a * num2.b) + (num1.b * num2.a);
    product.result = sqrt(pow(product.a, 2) + pow(product.b, 2));
    return product;
}

void displayComplex(Complex num) {
    printf("%.2f + %.2fi\n", num.a, num.b);
}

int main() {
    Complex num1, num2, sum, product;
    int choice;

    printf("Enter the coefficients a and b for the first complex number: ");
    scanf("%lf%lf", &num1.a, &num1.b);
    printf("Enter the coefficients a and b for the second complex number: ");
    scanf("%lf%lf", &num2.a, &num2.b);

    printf("\n1. Addition\n2. Multiplication\n3. Exit\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            sum = complexAddition(num1, num2);
            printf("The sum of the complex numbers is: ");
            displayComplex(sum);
            break;
        case 2:
            product = complexMultiplication(num1, num2);
            printf("The product of the complex numbers is: ");
            displayComplex(product);
            break;
        case 3:
            printf("Exiting the program...");
            break;
        default:
            printf("Invalid choice, please try again.");
    }

    return 0;
}