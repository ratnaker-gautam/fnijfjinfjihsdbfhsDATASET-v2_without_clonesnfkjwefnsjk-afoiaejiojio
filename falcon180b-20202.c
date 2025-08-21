//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

int main() {
    int num1, num2, result;
    
    printf("Enter first number: ");
    scanf("%d", &num1);
    printf("Enter second number: ");
    scanf("%d", &num2);
    
    // Addition
    result = num1 + num2;
    printf("\nResult: %d\n", result);
    
    // Subtraction
    result = num1 - num2;
    printf("Result: %d\n", result);
    
    // Multiplication
    result = num1 * num2;
    printf("Result: %d\n", result);
    
    // Division
    if (num2!= 0) {
        result = num1 / num2;
        printf("Result: %d\n", result);
    } else {
        printf("Error! Division by zero.\n");
    }
    
    // Modulus
    result = num1 % num2;
    printf("Result: %d\n", result);
    
    // Square
    result = num1 * num1;
    printf("Result: %d\n", result);
    
    // Cube
    result = num1 * num1 * num1;
    printf("Result: %d\n", result);
    
    // Square root
    result = sqrt(num1);
    printf("Result: %d\n", result);
    
    // Power
    result = pow(num1, num2);
    printf("Result: %d\n", result);
    
    return 0;
}