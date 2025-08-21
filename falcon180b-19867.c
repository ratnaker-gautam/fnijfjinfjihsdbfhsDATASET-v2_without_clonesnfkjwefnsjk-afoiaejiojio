//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: beginner-friendly
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

// Function to calculate the sum of the series 1+1/2+1/3+...+1/n
double sumOfSeries(int n){
    double sum = 0;
    for(int i=1; i<=n; i++){
        sum += 1.0/i;
    }
    return sum;
}

// Function to calculate the product of the series 1+2+3+...+n
long long int productOfSeries(int n){
    long long int product = 1;
    for(int i=1; i<=n; i++){
        product *= i;
    }
    return product;
}

// Function to calculate the factorial of a given number
int factorial(int n){
    int fact = 1;
    for(int i=1; i<=n; i++){
        fact *= i;
    }
    return fact;
}

// Function to calculate the square root of a given number
double sqrt(double num){
    return sqrt(num);
}

// Function to calculate the power of a given number
double power(double base, double exponent){
    return pow(base, exponent);
}

int main(){
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    // Calculate the sum of the series 1+1/2+1/3+...+1/n
    printf("The sum of the series 1+1/2+1/3+...+1/n is: %.2f\n", sumOfSeries(n));

    // Calculate the product of the series 1+2+3+...+n
    printf("The product of the series 1+2+3+...+n is: %lld\n", productOfSeries(n));

    // Calculate the factorial of the given number
    printf("The factorial of %d is: %d\n", n, factorial(n));

    // Calculate the square root of the given number
    printf("The square root of %d is: %.2f\n", n, sqrt(n));

    // Calculate the power of the given number
    printf("%.2f raised to the power of %.2f is: %.2f\n", n, 2.0, power(n, 2.0));

    return 0;
}