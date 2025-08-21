//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: happy
#include <stdio.h> 
#include <math.h> 

// Function to perform addition 
int add(int a, int b) 
{ 
    return (a + b); 
} 

// Function to perform subtraction 
int subtract(int a, int b) 
{ 
    return (a - b); 
} 

// Function to perform multiplication 
int multiply(int a, int b) 
{ 
    return (a * b); 
} 

// Function to perform division 
int divide(int a, int b) 
{ 
    return (a / b); 
} 

// Function to calculate square root 
double squareRoot(double num) 
{ 
    return sqrt(num); 
} 

// Function to calculate exponentiation 
double power(double base, double exponent) 
{ 
    return pow(base, exponent); 
} 

// Function to calculate factorial 
int factorial(int num) 
{ 
    if (num == 0) 
        return 1; 
    else 
        return num * factorial(num - 1); 
} 

// Function to calculate natural logarithm 
double naturalLog(double num) 
{ 
    return log(num); 
} 

int main() 
{ 
    int choice; 
    double num1, num2; 
    printf("Enter your choice:\n"); 
    printf("1. Add\n"); 
    printf("2. Subtract\n"); 
    printf("3. Multiply\n"); 
    printf("4. Divide\n"); 
    printf("5. Square Root\n"); 
    printf("6. Exponentiation\n"); 
    printf("7. Factorial\n"); 
    printf("8. Natural Logarithm\n"); 
    printf("9. Exit\n"); 
    scanf("%d", &choice); 
    switch(choice) 
    { 
        case 1: 
            printf("Enter two numbers to add: "); 
            scanf("%d %d", &num1, &num2); 
            printf("Result: %d\n", add(num1, num2)); 
            break; 
        case 2: 
            printf("Enter two numbers to subtract: "); 
            scanf("%d %d", &num1, &num2); 
            printf("Result: %d\n", subtract(num1, num2)); 
            break; 
        case 3: 
            printf("Enter two numbers to multiply: "); 
            scanf("%d %d", &num1, &num2); 
            printf("Result: %d\n", multiply(num1, num2)); 
            break; 
        case 4: 
            printf("Enter two numbers to divide: "); 
            scanf("%lf %lf", &num1, &num2); 
            printf("Result: %lf\n", divide(num1, num2)); 
            break; 
        case 5: 
            printf("Enter a number to find square root: "); 
            scanf("%lf", &num1); 
            printf("Result: %lf\n", squareRoot(num1)); 
            break; 
        case 6: 
            printf("Enter two numbers to raise to power: "); 
            scanf("%lf %lf", &num1, &num2); 
            printf("Result: %lf\n", power(num1, num2)); 
            break; 
        case 7: 
            printf("Enter a number to find factorial: "); 
            scanf("%d", &num1); 
            printf("Result: %d\n", factorial(num1)); 
            break; 
        case 8: 
            printf("Enter a number to find natural logarithm: "); 
            scanf("%lf", &num1); 
            printf("Result: %lf\n", naturalLog(num1)); 
            break; 
        case 9: 
            printf("Thank you for using the calculator!\n"); 
            break; 
        default: 
            printf("Invalid choice!\n"); 
            break; 
    } 
    return 0; 
}