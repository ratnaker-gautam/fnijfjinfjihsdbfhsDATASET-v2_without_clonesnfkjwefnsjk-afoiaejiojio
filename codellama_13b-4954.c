//Code Llama-13B DATASET v1.0 Category: Math exercise ; Style: relaxed
// Unique C Math Exercise Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to generate a random number between 0 and 10
double random_number() {
    return (double)rand() / RAND_MAX * 10;
}

// Function to calculate the square of a number
double square(double x) {
    return x * x;
}

// Function to calculate the cube of a number
double cube(double x) {
    return x * x * x;
}

// Function to calculate the sum of the squares of the first n natural numbers
double sum_of_squares(int n) {
    double sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += square(i);
    }
    return sum;
}

// Function to calculate the sum of the cubes of the first n natural numbers
double sum_of_cubes(int n) {
    double sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += cube(i);
    }
    return sum;
}

// Function to calculate the difference between the sum of the squares and the sum of the cubes
double difference(int n) {
    return sum_of_squares(n) - sum_of_cubes(n);
}

// Function to calculate the difference between the sum of the squares and the sum of the cubes
// using the formula for the sum of the first n natural numbers
double difference_formula(int n) {
    return (n * (n + 1) * (2 * n + 1)) / 6 - (n * (n + 1) * (n + 2)) / 3;
}

// Function to print the result
void print_result(int n) {
    printf("The difference between the sum of the squares and the sum of the cubes of the first %d natural numbers is %f\n", n, difference(n));
}

int main() {
    srand(time(0));
    int n = (int)random_number();
    print_result(n);
    return 0;
}