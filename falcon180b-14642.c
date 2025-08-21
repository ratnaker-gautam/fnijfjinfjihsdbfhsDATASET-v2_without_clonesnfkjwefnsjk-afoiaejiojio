//Falcon-180B DATASET v1.0 Category: Educational ; Style: unmistakable
#include <stdio.h>

// Define a function to print a message
void print_message(char* message) {
    printf("%s\n", message);
}

// Define a function to calculate the factorial of a number
int calculate_factorial(int num) {
    int factorial = 1;
    for (int i = 1; i <= num; i++) {
        factorial *= i;
    }
    return factorial;
}

// Define a function to calculate the Fibonacci sequence
int calculate_fibonacci(int num) {
    if (num <= 1) {
        return num;
    } else {
        return calculate_fibonacci(num - 1) + calculate_fibonacci(num - 2);
    }
}

// Define a function to calculate the sum of even numbers
int calculate_even_sum(int num) {
    int sum = 0;
    for (int i = 1; i <= num; i++) {
        if (i % 2 == 0) {
            sum += i;
        }
    }
    return sum;
}

// Define a function to calculate the product of odd numbers
int calculate_odd_product(int num) {
    int product = 1;
    for (int i = 1; i <= num; i++) {
        if (i % 2!= 0) {
            product *= i;
        }
    }
    return product;
}

int main() {
    print_message("Hello, world!");
    printf("The factorial of 5 is %d\n", calculate_factorial(5));
    printf("The 10th number in the Fibonacci sequence is %d\n", calculate_fibonacci(10));
    printf("The sum of even numbers from 1 to 10 is %d\n", calculate_even_sum(10));
    printf("The product of odd numbers from 1 to 10 is %d\n", calculate_odd_product(10));
    return 0;
}